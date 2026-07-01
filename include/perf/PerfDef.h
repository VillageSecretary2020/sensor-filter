#ifndef PERFDEF_H
#define PERFDEF_H
#include <QtGlobal>
struct PerfStat {
  qint64 frameUs;
  qint64 udpRate;
  qint64 uiUs;
  qint64 memKb;
  double cpu;
};
#endif
