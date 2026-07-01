#include "include/storage/DataStorage.h"
#include "include/config/AppConfig.h"
#include <QDateTime>
#include <QDir>
DataStorage &DataStorage::Instance() {
  static DataStorage ins;
  return ins;
}
DataStorage::DataStorage() {
  timer_.setInterval(AppConfig::Instance().storageFlushMs);
  connect(&timer_, SIGNAL(timeout()), this, SLOT(autoFlush()));
}
bool DataStorage::init() {
  auto &cfg = AppConfig::Instance();
  if (!cfg.enableStorage)
    return false;
  QDir d(cfg.storagePath);
  if (!d.exists())
    d.mkdir(".");
  QString fname = cfg.storagePath + "/" +
                  QDateTime::currentDateTime().toString("yyyyMMdd") + ".csv";
  f_.setFileName(fname);
  if (!f_.open(QIODevice::Append | QIODevice::Text)) {
    LOG_ERROR("open csv failed");
    return false;
  }
  st_.setDevice(&f_);
  timer_.start();
  return true;
}
void DataStorage::writeRecord(const BatchChannelData &d) {
  cache.append(d);
  if (cache.size() >= MAX_CACHE)
    flush();
}
void DataStorage::flush() {
  for (auto &p : cache) {
    st_ << p.timestamp << "," << p.seq;
    for (int i = 0; i < Constants::MAX_CHANNEL_COUNT; i++) {
      auto &ch = p.channels[i];
      st_ << "," << ch.raw << "," << ch.ema << "," << ch.butterworth << ","
          << ch.median << "," << ch.fftNotch << "," << ch.ema2;
    }
    st_ << "\n";
  }
  cache.clear();
  st_.flush();
}
void DataStorage::autoFlush() { flush(); }