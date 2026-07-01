#include "../include/ui/ChannelWidget.h"
#include "../include/config/AppConfig.h"
#include <QFont>
#include <QMouseEvent>

ChannelWidget::ChannelWidget(int chIdx, QWidget *parent)
    : QWidget(parent), m_chIdx(chIdx), m_intRaw(0), m_intEma(0), m_intBt(0),
      m_intMed(0), m_intFft(0), m_intEma2(0),
      MAX_POINT(AppConfig::Instance().maxPlotPoint), m_isMaxPlot(false) {
  QVBoxLayout *mainLay = new QVBoxLayout(this);
  mainLay->setSpacing(4);

  QLabel *title = new QLabel(QString::fromLocal8Bit("===== 通道%1 =====").arg(chIdx + 1));
  QFont ft = title->font();
  ft.setBold(true);
  title->setFont(ft);
  mainLay->addWidget(title);

  QHBoxLayout *layCheck = new QHBoxLayout;
  m_checkRaw = new QCheckBox(QString::fromLocal8Bit("原始"));
  m_checkRaw->setChecked(true);
  m_checkEma = new QCheckBox(QString::fromLocal8Bit("EMA"));
  m_checkBt = new QCheckBox(QString::fromLocal8Bit("巴特沃斯"));
  m_checkMed = new QCheckBox(QString::fromLocal8Bit("中值"));
  m_checkFft = new QCheckBox(QString::fromLocal8Bit("FFT陷波"));
  m_checkEma2 = new QCheckBox(QString::fromLocal8Bit("二阶EMA"));
  layCheck->addWidget(m_checkRaw);
  layCheck->addWidget(m_checkEma);
  layCheck->addWidget(m_checkBt);
  layCheck->addWidget(m_checkMed);
  layCheck->addWidget(m_checkFft);
  layCheck->addWidget(m_checkEma2);
  mainLay->addLayout(layCheck);

  QHBoxLayout *layVal = new QHBoxLayout;
  m_labRawVal = new QLabel("Raw:0.000");
  m_labEmaVal = new QLabel("Ema:0.000");
  m_labBtVal = new QLabel("Bt:0.000");
  m_labMedVal = new QLabel("Med:0.000");
  m_labFftVal = new QLabel("Fft:0.000");
  m_labEma2Val = new QLabel("Ema2:0.000");
  layVal->addWidget(m_labRawVal);
  layVal->addWidget(m_labEmaVal);
  layVal->addWidget(m_labBtVal);
  layVal->addWidget(m_labMedVal);
  layVal->addWidget(m_labFftVal);
  layVal->addWidget(m_labEma2Val);
  mainLay->addLayout(layVal);

  QHBoxLayout *layInt = new QHBoxLayout;
  m_labRawInt = new QLabel("RawInt:0.000");
  m_labEmaInt = new QLabel("EmaInt:0.000");
  m_labBtInt = new QLabel("BtInt:0.000");
  m_labMedInt = new QLabel("MedInt:0.000");
  m_labFftInt = new QLabel("FftInt:0.000");
  m_labEma2Int = new QLabel("Ema2Int:0.000");
  layInt->addWidget(m_labRawInt);
  layInt->addWidget(m_labEmaInt);
  layInt->addWidget(m_labBtInt);
  layInt->addWidget(m_labMedInt);
  layInt->addWidget(m_labFftInt);
  layInt->addWidget(m_labEma2Int);
  mainLay->addLayout(layInt);

  m_plot = new QCustomPlot;
  m_plot->legend->setVisible(true);
  m_plot->xAxis->setLabel(QString::fromLocal8Bit("采样点"));
  m_plot->yAxis->setLabel(QString::fromLocal8Bit("信号值"));
  m_plot->setMouseTracking(true);
  m_plot->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);

  m_plot->addGraph();
  m_plot->graph(0)->setName(QString::fromLocal8Bit("原始"));
  m_plot->graph(0)->setPen(QPen(Qt::red, 1));
  m_plot->addGraph();
  m_plot->graph(1)->setName(QString::fromLocal8Bit("EMA"));
  m_plot->graph(1)->setPen(QPen(Qt::green, 2));
  m_plot->addGraph();
  m_plot->graph(2)->setName(QString::fromLocal8Bit("巴特沃斯"));
  m_plot->graph(2)->setPen(QPen(Qt::blue, 2));
  m_plot->addGraph();
  m_plot->graph(3)->setName(QString::fromLocal8Bit("中值"));
  m_plot->graph(3)->setPen(QPen(Qt::magenta, 2));
  m_plot->addGraph();
  m_plot->graph(4)->setName(QString::fromLocal8Bit("FFT陷波"));
  m_plot->graph(4)->setPen(QPen(Qt::cyan, 2));
  m_plot->addGraph();
  m_plot->graph(5)->setName(QString::fromLocal8Bit("二阶EMA"));
  m_plot->graph(5)->setPen(QPen(Qt::darkYellow, 2));

  connect(m_plot, SIGNAL(mouseDoubleClick(QMouseEvent *)), this,
          SLOT(slotPlotDoubleClick(QMouseEvent *)));
  mainLay->addWidget(m_plot, 1);
}

void ChannelWidget::slotPlotDoubleClick(QMouseEvent *) {
  emit sigDoubleClickPlot(m_chIdx);
}

void ChannelWidget::setMaximizePlot(bool max) { m_isMaxPlot = max; }

void ChannelWidget::clearAll() {
  m_xBuf.clear();
  m_yRaw.clear();
  m_yEma.clear();
  m_yBt.clear();
  m_yMed.clear();
  m_yFft.clear();
  m_yEma2.clear();
  m_intRaw = m_intEma = m_intBt = m_intMed = m_intFft = m_intEma2 = 0.0;
  m_plot->replot();
}

void ChannelWidget::updateData(double x, const ChannelFilterData &data) {
  m_labRawVal->setText(QString("Raw:%1").arg(data.raw, 0, 'f', 4));
  m_labEmaVal->setText(QString("Ema:%1").arg(data.ema, 0, 'f', 4));
  m_labBtVal->setText(QString("Bt:%1").arg(data.butterworth, 0, 'f', 4));
  m_labMedVal->setText(QString("Med:%1").arg(data.median, 0, 'f', 4));
  m_labFftVal->setText(QString("Fft:%1").arg(data.fftNotch, 0, 'f', 4));
  m_labEma2Val->setText(QString("Ema2:%1").arg(data.ema2, 0, 'f', 4));

  m_intRaw += data.raw;
  m_intEma += data.ema;
  m_intBt += data.butterworth;
  m_intMed += data.median;
  m_intFft += data.fftNotch;
  m_intEma2 += data.ema2;

  if (m_xBuf.size() >= MAX_POINT) {
    m_intRaw -= m_yRaw.first();
    m_intEma -= m_yEma.first();
    m_intBt -= m_yBt.first();
    m_intMed -= m_yMed.first();
    m_intFft -= m_yFft.first();
    m_intEma2 -= m_yEma2.first();

    m_xBuf.removeFirst();
    m_yRaw.removeFirst();
    m_yEma.removeFirst();
    m_yBt.removeFirst();
    m_yMed.removeFirst();
    m_yFft.removeFirst();
    m_yEma2.removeFirst();
  }

  m_labRawInt->setText(QString("RawInt:%1").arg(m_intRaw, 0, 'f', 4));
  m_labEmaInt->setText(QString("EmaInt:%1").arg(m_intEma, 0, 'f', 4));
  m_labBtInt->setText(QString("BtInt:%1").arg(m_intBt, 0, 'f', 4));
  m_labMedInt->setText(QString("MedInt:%1").arg(m_intMed, 0, 'f', 4));
  m_labFftInt->setText(QString("FftInt:%1").arg(m_intFft, 0, 'f', 4));
  m_labEma2Int->setText(QString("Ema2Int:%1").arg(m_intEma2, 0, 'f', 4));

  m_xBuf.append(x);
  m_yRaw.append(data.raw);
  m_yEma.append(data.ema);
  m_yBt.append(data.butterworth);
  m_yMed.append(data.median);
  m_yFft.append(data.fftNotch);
  m_yEma2.append(data.ema2);

  m_plot->graph(0)->setData(
      m_checkRaw->isChecked() ? m_xBuf : QVector<double>(),
      m_checkRaw->isChecked() ? m_yRaw : QVector<double>());
  m_plot->graph(1)->setData(
      m_checkEma->isChecked() ? m_xBuf : QVector<double>(),
      m_checkEma->isChecked() ? m_yEma : QVector<double>());
  m_plot->graph(2)->setData(m_checkBt->isChecked() ? m_xBuf : QVector<double>(),
                            m_checkBt->isChecked() ? m_yBt : QVector<double>());
  m_plot->graph(3)->setData(
      m_checkMed->isChecked() ? m_xBuf : QVector<double>(),
      m_checkMed->isChecked() ? m_yMed : QVector<double>());
  m_plot->graph(4)->setData(
      m_checkFft->isChecked() ? m_xBuf : QVector<double>(),
      m_checkFft->isChecked() ? m_yFft : QVector<double>());
  m_plot->graph(5)->setData(
      m_checkEma2->isChecked() ? m_xBuf : QVector<double>(),
      m_checkEma2->isChecked() ? m_yEma2 : QVector<double>());

  m_plot->rescaleAxes();
  m_plot->replot(QCustomPlot::rpQueuedReplot);
}
