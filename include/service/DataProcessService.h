#ifndef DATAPROCESS_H
#define DATAPROCESS_H
#include "../algorithm/FilterInterface.h"
#include "../data/ChannelData.h"
#include "../transport/UDPService.h"
#include "../service/DataParseService.h"  // 新增这一行
#include "../utils/CommonDefs.h"
#include <QObject>
#include <QThread>
#include <memory>
class DataProcessService : public QObject {
    Q_OBJECT
public:
    // 新增支持parent的构造
    explicit DataProcessService(QObject *parent = 0);
    ~DataProcessService();
    Error start();
    void stop();
    void setFilterParam(float alpha, float cut, int win);
signals:
    void sigNewData(const BatchChannelData &);
private slots:
    void onUdpRecv(const QByteArray &);

private:
    UniquePtr<UDPService> udp_;
    UniquePtr<DataParseService> parser_;
    struct FilterGroup {
        UniquePtr<IFilter> ema, ema2, butter, med, fft;
    } chFilter[Constants::MAX_CHANNEL_COUNT];
    int seq_;
    bool run_;
    float a_, cut_;
    int win_;
};
#endif
