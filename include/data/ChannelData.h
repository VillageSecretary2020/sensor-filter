#ifndef CHANNELDATA_H
#define CHANNELDATA_H
#include "../utils/CommonDefs.h"
#include <QByteArray>

struct ChannelFilterData {
  float raw;
  float ema;
  float butterworth;
  float median;
  float fftNotch;
  float ema2;
};

struct BatchChannelData {
  double timestamp;
  int seq;
  ChannelFilterData channels[Constants::MAX_CHANNEL_COUNT];
};

struct RawChannelData {
  int val[Constants::MAX_CHANNEL_COUNT];
};
#endif