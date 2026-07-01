#ifndef PERFMON_H
#define PERFMON_H
#include "PerfDef.h"
#include <QObject>
#include <QTimer>
class PerfMonitor : public QObject {
  Q_OBJECT
public:
  static PerfMonitor &Instance();
  void startMonitor();
  void recordFrameStart();
  void recordFrameEnd();
signals:
  void sigStat(const PerfStat &);
private slots:
  void tick();

private:
  PerfMonitor();
  QTimer timer_;
  qint64 frameStartTs;
  qint64 udpCnt;
  PerfStat stat;
};
#endif