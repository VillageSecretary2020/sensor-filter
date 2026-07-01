#include "include/alarm/AlarmManager.h"
#include "include/config/AppConfig.h"
#include <QDateTime>
AlarmManager &AlarmManager::Instance() {
  static AlarmManager ins;
  return ins;
}
AlarmManager::AlarmManager() {
  timer_.setInterval(500);
  connect(&timer_, SIGNAL(timeout()), this, SLOT(flushTick()));
  memset(holdCnt, 0, sizeof(holdCnt));
}
void AlarmManager::init() {
  if (AppConfig::Instance().alarmEnable)
    timer_.start();
}
void AlarmManager::push(const AlarmInfo &info) { q_.enqueue(info); }
void AlarmManager::flushTick() {
  while (!q_.isEmpty())
    emit sigAlarm(q_.dequeue());
}
void AlarmManager::checkChannelData(const BatchChannelData &data) {
  auto &cfg = AppConfig::Instance();
  if (!cfg.alarmEnable)
    return;
  for (int i = 0; i < Constants::MAX_CHANNEL_COUNT; i++) {
    float v = data.channels[i].raw;
    if (fabs(v) > cfg.alarmThreshold) {
      holdCnt[i]++;
      if (holdCnt[i] >= cfg.alarmHoldCnt) {
        AlarmInfo ai;
        ai.type = ALARM_OVERFLOW;
        ai.ch = i;
        ai.val = v;
        ai.thr = cfg.alarmThreshold;
        ai.msg = QString(QString::fromLocal8Bit("通道%1数值超限")).arg(i + 1);
        ai.ts = QDateTime::currentMSecsSinceEpoch();
        push(ai);
        holdCnt[i] = 0;
      }
    } else
      holdCnt[i] = 0;
  }
}
