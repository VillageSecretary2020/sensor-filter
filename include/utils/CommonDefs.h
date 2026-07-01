#ifndef COMMONDEFS_H
#define COMMONDEFS_H
#include <QDebug>
#include <QString>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>

#define LOG_DEBUG(fmt)                                                         \
  qDebug() << QString("[DEBUG %1:%2]").arg(__FILE__).arg(__LINE__) << fmt
#define LOG_INFO(fmt)                                                          \
  qInfo() << QString("[INFO  %1:%2]").arg(__FILE__).arg(__LINE__) << fmt
#define LOG_WARN(fmt)                                                          \
  qWarning() << QString("[WARN  %1:%2]").arg(__FILE__).arg(__LINE__) << fmt
#define LOG_ERROR(fmt)                                                         \
  qCritical() << QString("[ERROR %1:%2]").arg(__FILE__).arg(__LINE__) << fmt

template <typename T> using UniquePtr = std::unique_ptr<T>;
template <typename T> using SharedPtr = std::shared_ptr<T>;

enum class ErrorCode : int32_t {
  SUCCESS = 0,
  UDP_BIND_FAILED = 1001,
  DATA_PARSE_FAILED = 1002,
  FILTER_INIT_FAILED = 1003,
  THREAD_START_FAILED = 1004
};

namespace Constants {
const int MAX_CHANNEL_COUNT = 32;
const int SAMPLE_RATE = 2000;
const float NOISE_RANGE = 0.2f;
const int STATIC_CNT = 400;
const float POWER_FREQ = 50.0f;
const int FFT_WIN_SIZE = 256;
const int DEFAULT_UDP_PORT = 5060;
} // namespace Constants
#endif