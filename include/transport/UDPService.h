#ifndef UDPSERVICE_H
#define UDPSERVICE_H
#include "../data/ChannelData.h"
#include "../utils/Error.h"
#include "../utils/CommonDefs.h"
#include <QObject>
#include <functional>

class UDPService : public QObject {
  Q_OBJECT
public:
  using RecvCb = std::function<void(const QByteArray &)>;
  explicit UDPService(QObject *p = nullptr) : QObject(p) {}
  virtual ~UDPService() = default;
  virtual Error start(int port) = 0;
  virtual void stop() = 0;
  virtual bool running() const = 0;
//  void setCb(RecvCb cb) { cb_ = std::move(cb); }
signals:
    // 收到数据时发射信号
    void sigRecvData(const QByteArray& buf);
protected:
  RecvCb cb_;
};
#endif
