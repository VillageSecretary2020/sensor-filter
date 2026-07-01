#ifndef STORAGE_H
#define STORAGE_H
#include "../data/ChannelData.h"
#include <QFile>
#include <QObject>
#include <QTimer>
class DataStorage : public QObject {
  Q_OBJECT
public:
  static DataStorage &Instance();
  bool init();
  void writeRecord(const BatchChannelData &data);
  void flush();
private slots:
  void autoFlush();

private:
  DataStorage();
  QFile f_;
  QTextStream st_;
  QTimer timer_;
  QList<BatchChannelData> cache;
  const int MAX_CACHE = 200;
};
#endif