#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "../include/alarm/AlarmDef.h"
#include "../include/perf/PerfDef.h"
#include "../include/service/DataProcessService.h"
#include "ChannelWidget.h"
#include <QDoubleSpinBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QMainWindow>
#include <QPushButton>
#include <QScrollArea>
#include <QSpinBox>
#include <QTabWidget>
#include <QVBoxLayout>
#include <QVector>

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget *parent = 0);
    ~MainWindow();

private:
    void initUI();
    void createGlobalTab();
    void createChannelTab();
    void createAlarmTab();
    void createPerfTab();
    void refreshChannelLayout();
    void clearAllChannelData();
private slots:
    void slotParamChanged();
    void slotToggleReceive();
    void slotResetAllCurve();
    void slotRecvAllData(const BatchChannelData &pack);
    void slotSingleChannelMax(int chIdx);
    void slotNewAlarm(const AlarmInfo &info);
    void slotPerfUpdate(const PerfStat &stat);
    void slotSaveConfig();
    void slotRefreshChannelVisible();
    void slotSelectAllChannel();
    void slotClearAllChannel();

private:
    QTabWidget *m_tabWidget;
    // 全局参数页
    QSpinBox *m_spinUdpPort;
    QSpinBox *m_spinFrameRate;
    QDoubleSpinBox *m_spinAlpha;
    QDoubleSpinBox *m_spinCutoff;
    QSpinBox *m_spinMedWin;
    QSpinBox *m_spinMaxPoint;
    QDoubleSpinBox *m_spinAlarmThr;
    QSpinBox *m_spinAlarmHold;
    QCheckBox *m_checkStorage;
    QCheckBox *m_checkAlarm;
    QCheckBox *m_checkPerf;
    QPushButton *m_btnRecvCtrl;
    QPushButton *m_btnReset;
    QPushButton *m_btnSaveCfg;
    // 通道筛选
    QVector<QCheckBox *> m_chSelectCbx;
    QPushButton *m_btnSelectAll;
    QPushButton *m_btnClearAll;
    // 通道绘图区
    QWidget *m_scrollContent;
    QVBoxLayout *m_scrollLayout;
    QScrollArea *m_scrollArea;
    QVector<ChannelWidget *> m_chWidList;
    // 告警面板
    QListWidget *m_alarmList;
    // 性能面板
    QLabel *m_lblFrameUs;
    QLabel *m_lblUdpRate;
    QLabel *m_lblMem;
    // 业务服务
    DataProcessService *m_dataService;
    int m_maxChIndex;
    bool m_isFullMax;
};
#endif
