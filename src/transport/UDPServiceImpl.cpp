#include "include/transport/UDPServiceImpl.h"
#include <QHostAddress>
UDPServiceImpl::UDPServiceImpl(QObject *p) : UDPService(p), run_(false) {
  sock_ = new QUdpSocket(this);
  connect(sock_, SIGNAL(readyRead()), this, SLOT(onReadyRead()));
}
Error UDPServiceImpl::start(int port) {
  if (run_)
    return Error(ErrorCode::SUCCESS, "running");
  if (!sock_->bind(QHostAddress::Any, port)) {
    return Error(ErrorCode::UDP_BIND_FAILED,
                 sock_->errorString().toStdString());
  }
  run_ = true;
  LOG_INFO(QString("UDP bind port %1 ok").arg(port));
  return Error();
}
void UDPServiceImpl::stop() {
  if (!run_)
    return;
  sock_->abort();
  run_ = false;
  LOG_INFO("UDP stop");
}
bool UDPServiceImpl::running() const { return run_; }
void UDPServiceImpl::onReadyRead(){
    while(sock_->hasPendingDatagrams()){
        QByteArray dat;
        dat.resize(sock_->pendingDatagramSize());
        sock_->readDatagram(dat.data(),dat.size());
        // 替换原来回调，改为发信号
        emit sigRecvData(dat);
    }
}
//void UDPServiceImpl::onReadyRead() {
//  while (sock_->hasPendingDatagrams()) {
//    QByteArray dat;
//    dat.resize(sock_->pendingDatagramSize());
//    sock_->readDatagram(dat.data(), dat.size());
//    if (cb_)
//      cb_(dat);
//  }
//}
