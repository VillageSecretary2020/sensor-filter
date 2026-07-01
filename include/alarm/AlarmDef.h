#ifndef ALARMDEF_H
#define ALARMDEF_H
#include "../data/ChannelData.h"
#include <QString>
enum AlarmType { ALARM_OVERFLOW, ALARM_UDP_LOST, ALARM_THREAD_BLOCK };
struct AlarmInfo {
  AlarmType type;
  int ch;
  double val, thr;
  QString msg;
  qint64 ts;
};
#endif