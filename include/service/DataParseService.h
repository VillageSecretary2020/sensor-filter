#ifndef DATAPARSE_H
#define DATAPARSE_H
#include "../data/ChannelData.h"
#include "../utils/Error.h"
#include <QByteArray>
class DataParseService {
public:
  Error parse(const QByteArray &buf, RawChannelData &out);
};
#endif