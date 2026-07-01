#include "include/service/DataParseService.h"
Error DataParseService::parse(const QByteArray &buf, RawChannelData &out)
{
  const uchar head = 0x10, end = 0x5A;
  int bPos = buf.indexOf(head), ePos = buf.indexOf(end);
  if (bPos == -1 || ePos == -1 || ePos - bPos != 1 || buf.size() < bPos + 70)
  {
    return Error(ErrorCode::DATA_PARSE_FAILED, "invalid frame");
  }
  const uchar *p = (const uchar *)buf.constData() + bPos;
  for (int i = 0; i < Constants::MAX_CHANNEL_COUNT; i++)
  {
    uchar h = p[6 + i * 2 + 1];
    uchar l = p[6 + i * 2];
    int val = (h >= 0x80) ? (h * 256 + l - 65536) : (h * 256 + l);
    out.val[i] = val;
  }
  return Error();
}