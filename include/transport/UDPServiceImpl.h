#ifndef UDPIMPL_H
#define UDPIMPL_H
#include "UDPService.h"
#include <QUdpSocket>
class UDPServiceImpl : public UDPService {
  Q_OBJECT
public:
  explicit UDPServiceImpl(QObject *p = nullptr);
  Error start(int port) override;
  void stop() override;
  bool running() const override;
private slots:
  void onReadyRead();

private:
  QUdpSocket *sock_;
  bool run_;
};
#endif