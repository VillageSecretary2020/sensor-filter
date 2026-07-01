#ifndef ALARMMGR_H
#define ALARMMGR_H
#include "AlarmDef.h"
#include <QObject>
#include <QQueue>
#include <QTimer>
class AlarmManager : public QObject {
  Q_OBJECT
public:
  static AlarmManager &Instance();
  void init();
  void push(const AlarmInfo &info);
  void checkChannelData(const BatchChannelData &data);
signals:
  void sigAlarm(const AlarmInfo &);
private slots:
  void flushTick();

private:
  AlarmManager();
  QQueue<AlarmInfo> q_;
  QTimer timer_;
  int holdCnt[Constants::MAX_CHANNEL_COUNT];
};
#endif