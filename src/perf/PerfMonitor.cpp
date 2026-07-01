#include "include/perf/PerfMonitor.h"
#include "include/config/AppConfig.h"
#include <QDateTime>
PerfMonitor &PerfMonitor::Instance() {
  static PerfMonitor ins;
  return ins;
}
PerfMonitor::PerfMonitor() {
  timer_.setInterval(AppConfig::Instance().perfLogIntervalMs);
  connect(&timer_, SIGNAL(timeout()), this, SLOT(tick()));
}
void PerfMonitor::startMonitor() {
  if (AppConfig::Instance().perfMonitorEnable)
    timer_.start();
}
void PerfMonitor::recordFrameStart() {
  frameStartTs = QDateTime::currentMSecsSinceEpoch();
}
void PerfMonitor::recordFrameEnd() {
  qint64 end = QDateTime::currentMSecsSinceEpoch();
  stat.frameUs = (end - frameStartTs) * 1000;
  udpCnt++;
}
void PerfMonitor::tick() {
  stat.udpRate = udpCnt;
  udpCnt = 0;
  emit sigStat(stat);
}