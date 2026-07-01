#include "../include/ui/MainWindow.h"
#include "../include/alarm/AlarmManager.h"
#include "../include/config/AppConfig.h"
#include "../include/perf/PerfMonitor.h"
#include "../include/plugin/PluginManager.h"
#include "../include/storage/DataStorage.h"
#include <QDateTime>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), m_maxChIndex(-1), m_isFullMax(false) {
  // 全局初始化配置、告警、插件、性能
  auto &cfg = AppConfig::Instance();
  cfg.load();
  AlarmManager::Instance().init();
  PluginManager::Instance().loadAll(cfg.pluginDir);

  m_dataService = new DataProcessService(this);

  setWindowTitle(QString::fromLocal8Bit("32通道称重多滤波采集系统 Qt4.2"));
  resize(1400, 900);
  initUI();

  // 全局信号绑定
  connect(m_dataService, SIGNAL(sigNewData(const BatchChannelData &)), this,
          SLOT(slotRecvAllData(const BatchChannelData &)));
  connect(&AlarmManager::Instance(), SIGNAL(sigAlarm(const AlarmInfo &)), this,
          SLOT(slotNewAlarm(const AlarmInfo &)));
  connect(&PerfMonitor::Instance(), SIGNAL(sigStat(const PerfStat &)), this,
          SLOT(slotPerfUpdate(const PerfStat &)));
}

MainWindow::~MainWindow() { m_dataService->stop(); }

void MainWindow::initUI() {
  QWidget *central = new QWidget(this);
  QVBoxLayout *mainLay = new QVBoxLayout(central);
  setCentralWidget(central);

  m_tabWidget = new QTabWidget;
  createGlobalTab();
  createChannelTab();
  createAlarmTab();
  createPerfTab();
  mainLay->addWidget(m_tabWidget);
}

void MainWindow::createGlobalTab() {
  QWidget *tabGlobal = new QWidget;
  QVBoxLayout *lay = new QVBoxLayout(tabGlobal);

  QGroupBox *groupNet = new QGroupBox(QString::fromLocal8Bit("网络UDP"));
  QHBoxLayout *layNet = new QHBoxLayout(groupNet);
  layNet->addWidget(new QLabel(QString::fromLocal8Bit("UDP端口:")));
  m_spinUdpPort = new QSpinBox;
  m_spinUdpPort->setRange(1, 65535);
  m_spinUdpPort->setValue(AppConfig::Instance().udpPort);
  layNet->addWidget(m_spinUdpPort);
  lay->addWidget(groupNet);

  QGroupBox *groupFilter = new QGroupBox(QString::fromLocal8Bit("滤波参数"));
  QHBoxLayout *layFilter = new QHBoxLayout(groupFilter);
  layFilter->addWidget(new QLabel(QString::fromLocal8Bit("帧率:")));
  m_spinFrameRate = new QSpinBox;
  m_spinFrameRate->setRange(1, 20);
  m_spinFrameRate->setValue(AppConfig::Instance().frameRate);
  layFilter->addWidget(m_spinFrameRate);

  layFilter->addWidget(new QLabel(QString::fromLocal8Bit("最大绘图点数:")));
  m_spinMaxPoint = new QSpinBox;
  m_spinMaxPoint->setRange(100, 10000);
  m_spinMaxPoint->setValue(AppConfig::Instance().maxPlotPoint);
  layFilter->addWidget(m_spinMaxPoint);

  layFilter->addWidget(new QLabel(QString::fromLocal8Bit("EMA α:")));
  m_spinAlpha = new QDoubleSpinBox;
  m_spinAlpha->setRange(0.001, 0.3);
  m_spinAlpha->setValue(AppConfig::Instance().emaAlpha);
  layFilter->addWidget(m_spinAlpha);

  layFilter->addWidget(new QLabel(QString::fromLocal8Bit("巴特沃斯截止:")));
  m_spinCutoff = new QDoubleSpinBox;
  m_spinCutoff->setRange(1, 50);
  m_spinCutoff->setValue(AppConfig::Instance().butterCutoff);
  layFilter->addWidget(m_spinCutoff);

  layFilter->addWidget(new QLabel(QString::fromLocal8Bit("中值窗口:")));
  m_spinMedWin = new QSpinBox;
  m_spinMedWin->setRange(5, 100);
  m_spinMedWin->setValue(AppConfig::Instance().medWin);
  layFilter->addWidget(m_spinMedWin);
  lay->addWidget(groupFilter);

  QGroupBox *groupAlarm = new QGroupBox(QString::fromLocal8Bit("告警设置"));
  QHBoxLayout *layAlarm = new QHBoxLayout(groupAlarm);
  m_checkAlarm = new QCheckBox(QString::fromLocal8Bit("开启告警"));
  m_checkAlarm->setChecked(AppConfig::Instance().alarmEnable);
  layAlarm->addWidget(m_checkAlarm);
  layAlarm->addWidget(new QLabel(QString::fromLocal8Bit("超限阈值:")));
  m_spinAlarmThr = new QDoubleSpinBox;
  m_spinAlarmThr->setValue(AppConfig::Instance().alarmThreshold);
  layAlarm->addWidget(m_spinAlarmThr);
  layAlarm->addWidget(new QLabel(QString::fromLocal8Bit("防抖帧数:")));
  m_spinAlarmHold = new QSpinBox;
  m_spinAlarmHold->setValue(AppConfig::Instance().alarmHoldCnt);
  layAlarm->addWidget(m_spinAlarmHold);
  lay->addWidget(groupAlarm);

  QGroupBox *groupSwitch = new QGroupBox(QString::fromLocal8Bit("功能开关"));
  QHBoxLayout *laySwitch = new QHBoxLayout(groupSwitch);
  m_checkStorage = new QCheckBox(QString::fromLocal8Bit("数据持久化CSV"));
  m_checkStorage->setChecked(AppConfig::Instance().enableStorage);
  laySwitch->addWidget(m_checkStorage);
  m_checkPerf = new QCheckBox(QString::fromLocal8Bit("性能监控"));
  m_checkPerf->setChecked(AppConfig::Instance().perfMonitorEnable);
  laySwitch->addWidget(m_checkPerf);
  lay->addWidget(groupSwitch);

  QHBoxLayout *layBtn = new QHBoxLayout;
  m_btnRecvCtrl = new QPushButton(QString::fromLocal8Bit("开始接收"));
  m_btnReset = new QPushButton(QString::fromLocal8Bit("重置曲线"));
  m_btnSaveCfg = new QPushButton(QString::fromLocal8Bit("保存配置"));
  layBtn->addWidget(m_btnRecvCtrl);
  layBtn->addWidget(m_btnReset);
  layBtn->addWidget(m_btnSaveCfg);
  lay->addLayout(layBtn);

  // 绑定控件信号
  connect(m_spinUdpPort, SIGNAL(valueChanged(int)), this,
          SLOT(slotParamChanged()));
  connect(m_spinFrameRate, SIGNAL(valueChanged(int)), this,
          SLOT(slotParamChanged()));
  connect(m_spinMaxPoint, SIGNAL(valueChanged(int)), this,
          SLOT(slotParamChanged()));
  connect(m_spinAlpha, SIGNAL(valueChanged(double)), this,
          SLOT(slotParamChanged()));
  connect(m_spinCutoff, SIGNAL(valueChanged(double)), this,
          SLOT(slotParamChanged()));
  connect(m_spinMedWin, SIGNAL(valueChanged(int)), this,
          SLOT(slotParamChanged()));
  connect(m_btnRecvCtrl, SIGNAL(clicked()), this, SLOT(slotToggleReceive()));
  connect(m_btnReset, SIGNAL(clicked()), this, SLOT(slotResetAllCurve()));
  connect(m_btnSaveCfg, SIGNAL(clicked()), this, SLOT(slotSaveConfig()));

  m_tabWidget->addTab(tabGlobal, QString::fromLocal8Bit("全局配置"));
}

void MainWindow::createChannelTab() {
  QWidget *tabCh = new QWidget;
  QVBoxLayout *lay = new QVBoxLayout(tabCh);

  QGroupBox *groupSel = new QGroupBox(QString::fromLocal8Bit("通道筛选"));
  QHBoxLayout *laySel = new QHBoxLayout(groupSel);
  for (int i = 0; i < 32; i++) {
    QCheckBox *cb = new QCheckBox(QString::number(i + 1));
    m_chSelectCbx.append(cb);
    connect(cb, SIGNAL(toggled(bool)), this, SLOT(slotRefreshChannelVisible()));
    laySel->addWidget(cb);
  }
  m_btnSelectAll = new QPushButton(QString::fromLocal8Bit("全选"));
  m_btnClearAll = new QPushButton(QString::fromLocal8Bit("清空"));
  laySel->addWidget(m_btnSelectAll);
  laySel->addWidget(m_btnClearAll);
  connect(m_btnSelectAll, SIGNAL(clicked()), this,
          SLOT(slotSelectAllChannel()));
  connect(m_btnClearAll, SIGNAL(clicked()), this, SLOT(slotClearAllChannel()));
  lay->addWidget(groupSel);

  m_scrollArea = new QScrollArea;
  m_scrollArea->setWidgetResizable(true);
  m_scrollContent = new QWidget;
  m_scrollLayout = new QVBoxLayout(m_scrollContent);
  m_scrollArea->setWidget(m_scrollContent);
  lay->addWidget(m_scrollArea, 1);

  for (int i = 0; i < 32; i++) {
    ChannelWidget *w = new ChannelWidget(i);
    connect(w, SIGNAL(sigDoubleClickPlot(int)), this,
            SLOT(slotSingleChannelMax(int)));
    m_chWidList.append(w);
    m_scrollLayout->addWidget(w);
  }

  refreshChannelLayout();

  m_tabWidget->addTab(tabCh, QString::fromLocal8Bit("通道曲线"));
}

void MainWindow::createAlarmTab() {
  QWidget *tabAlarm = new QWidget;
  QVBoxLayout *lay = new QVBoxLayout(tabAlarm);
  m_alarmList = new QListWidget;
  lay->addWidget(m_alarmList);
  m_tabWidget->addTab(tabAlarm, QString::fromLocal8Bit("告警日志"));
}

void MainWindow::createPerfTab() {
  QWidget *tabPerf = new QWidget;
  QVBoxLayout *lay = new QVBoxLayout(tabPerf);
  m_lblFrameUs = new QLabel(QString::fromLocal8Bit("单帧处理耗时：0 us"));
  m_lblUdpRate = new QLabel(QString::fromLocal8Bit("UDP每秒帧数：0"));
  m_lblMem = new QLabel(QString::fromLocal8Bit("内存占用：0 KB"));
  lay->addWidget(m_lblFrameUs);
  lay->addWidget(m_lblUdpRate);
  lay->addWidget(m_lblMem);
  m_tabWidget->addTab(tabPerf, QString::fromLocal8Bit("性能监控"));
}

void MainWindow::slotSaveConfig() {
  auto &cfg = AppConfig::Instance();
  cfg.udpPort = m_spinUdpPort->value();
  cfg.frameRate = m_spinFrameRate->value();
  cfg.maxPlotPoint = m_spinMaxPoint->value();
  cfg.emaAlpha = m_spinAlpha->value();
  cfg.butterCutoff = m_spinCutoff->value();
  cfg.medWin = m_spinMedWin->value();
  cfg.alarmEnable = m_checkAlarm->isChecked();
  cfg.alarmThreshold = m_spinAlarmThr->value();
  cfg.alarmHoldCnt = m_spinAlarmHold->value();
  cfg.enableStorage = m_checkStorage->isChecked();
  cfg.perfMonitorEnable = m_checkPerf->isChecked();
  cfg.save();
}

void MainWindow::slotParamChanged() {
  m_dataService->setFilterParam(m_spinAlpha->value(), m_spinCutoff->value(),
                                m_spinMedWin->value());
}

void MainWindow::slotToggleReceive() {
  if (m_dataService->start().success()) {
    m_btnRecvCtrl->setText(QString::fromLocal8Bit("停止接收"));
    DataStorage::Instance().init();
  } else {
    m_dataService->stop();
    m_btnRecvCtrl->setText(QString::fromLocal8Bit("开始接收"));
  }
}

void MainWindow::slotResetAllCurve() { clearAllChannelData(); }

void MainWindow::clearAllChannelData() {
  for (auto w : m_chWidList)
    w->clearAll();
}

void MainWindow::slotRecvAllData(const BatchChannelData &pack) {
  for (int ch = 0; ch < 32; ch++) {
    if (m_chSelectCbx[ch]->isChecked()) {
      m_chWidList[ch]->updateData(pack.timestamp, pack.channels[ch]);
    }
  }
}

void MainWindow::slotSingleChannelMax(int chIdx) {
  if (!m_chSelectCbx[chIdx]->isChecked())
    return;
  if (m_maxChIndex == chIdx) {
    m_maxChIndex = -1;
    m_isFullMax = false;
  } else {
    m_maxChIndex = chIdx;
    m_isFullMax = true;
  }
  refreshChannelLayout();
}

void MainWindow::refreshChannelLayout() {
  bool needReset = false;
  if (m_maxChIndex != -1 && !m_chSelectCbx[m_maxChIndex]->isChecked()) {
    m_maxChIndex = -1;
    needReset = true;
  }
  if (needReset) {
    refreshChannelLayout();
    return;
  }

  for (int i = 0; i < 32; i++) {
    if (m_maxChIndex != -1) {
      m_chWidList[i]->setVisible(i == m_maxChIndex);
      m_chWidList[i]->setMaximizePlot(i == m_maxChIndex);
    } else {
      m_chWidList[i]->setVisible(m_chSelectCbx[i]->isChecked());
      m_chWidList[i]->setMaximizePlot(false);
    }
  }
}

void MainWindow::slotRefreshChannelVisible() {
  if (m_maxChIndex != -1 && !m_chSelectCbx[m_maxChIndex]->isChecked())
    m_maxChIndex = -1;
  refreshChannelLayout();
}

void MainWindow::slotSelectAllChannel() {
  for (auto cb : m_chSelectCbx)
    cb->setChecked(true);
}

void MainWindow::slotClearAllChannel() {
  for (auto cb : m_chSelectCbx)
    cb->setChecked(false);
}

void MainWindow::slotNewAlarm(const AlarmInfo &info) {
  QString text =
      QString::fromLocal8Bit("[%1] 通道%2 %3 数值:%4 阈值:%5")
          .arg(QDateTime::fromMSecsSinceEpoch(info.ts).toString("HH:mm:ss"))
          .arg(info.ch + 1)
          .arg(info.msg)
          .arg(info.val)
          .arg(info.thr);
  m_alarmList->addItem(text);
  m_alarmList->scrollToBottom();
}

void MainWindow::slotPerfUpdate(const PerfStat &stat) {
  m_lblFrameUs->setText(QString::fromLocal8Bit("单帧处理耗时：%1 us").arg(stat.frameUs));
  m_lblUdpRate->setText(QString::fromLocal8Bit("UDP每秒帧数：%1").arg(stat.udpRate));
  m_lblMem->setText(QString::fromLocal8Bit("内存占用：%1 KB").arg(stat.memKb));
}
