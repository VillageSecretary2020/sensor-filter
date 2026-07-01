#include "include/service/DataProcessService.h"
#include "include/transport/UDPServiceImpl.h"  // 新增此行
#include "include/alarm/AlarmManager.h"
#include "include/algorithm/ButterworthFilter.h"
#include "include/algorithm/Ema2Filter.h"
#include "include/algorithm/EmaFilter.h"
#include "include/algorithm/FftNotchFilter.h"
#include "include/algorithm/MedianFilter.h"
#include "include/config/AppConfig.h"
#include "include/perf/PerfMonitor.h"
#include "include/storage/DataStorage.h"
DataProcessService::DataProcessService(QObject *parent):QObject(parent),seq_(0),run_(false)
{
    auto& cfg = AppConfig::Instance();
    a_ = cfg.emaAlpha;
    cut_ = cfg.butterCutoff;
    win_ = cfg.medWin;
    udp_.reset(new UDPServiceImpl);
    parser_.reset(new DataParseService);
    for(int i=0;i<Constants::MAX_CHANNEL_COUNT;i++){
        chFilter[i].ema.reset(new EmaFilter(a_));
        chFilter[i].ema2.reset(new Ema2Filter(a_));
        chFilter[i].butter.reset(new ButterworthFilter(cut_));
        chFilter[i].med.reset(new MedianFilter(win_));
        chFilter[i].fft.reset(new FftNotchFilter);
    }
    connect(udp_.get(), SIGNAL(sigRecvData(const QByteArray&)),
            this, SLOT(onUdpRecv(const QByteArray&)));
//    udp_->setCb([this](const QByteArray&d){onUdpRecv(d);});
}
DataProcessService::~DataProcessService() { stop(); }
void DataProcessService::setFilterParam(float alpha, float cut, int win) {
    a_ = alpha;
    cut_ = cut;
    win_ = win;
    for (int i = 0; i < Constants::MAX_CHANNEL_COUNT; i++) {
        ((EmaFilter *)chFilter[i].ema.get())->setAlpha(a_);
        ((Ema2Filter *)chFilter[i].ema2.get())->setAlpha(a_);
        ((ButterworthFilter *)chFilter[i].butter.get())->setCutoff(cut_);
        ((MedianFilter *)chFilter[i].med.get())->setWin(win_);
    }
}
Error DataProcessService::start() {
    if (run_)
        return Error();
    auto &cfg = AppConfig::Instance();
    auto err = udp_->start(cfg.udpPort);
    if (!err.success())
        return err;
    run_ = true;
    PerfMonitor::Instance().startMonitor();
    return Error();
}
void DataProcessService::stop() {
    if (!run_)
        return;
    run_ = false;
    udp_->stop();
}
void DataProcessService::onUdpRecv(const QByteArray &buf) {
    if (!run_)
        return;
    PerfMonitor::Instance().recordFrameStart();
    RawChannelData raw;
    auto err = parser_->parse(buf, raw);
    if (!err.success())
        return;
    BatchChannelData pack;
    pack.timestamp = ++seq_;
    pack.seq = seq_;
    for (int ch = 0; ch < Constants::MAX_CHANNEL_COUNT; ch++) {
        float r = raw.val[ch];
        pack.channels[ch].raw = r;
        pack.channels[ch].ema = chFilter[ch].ema->update(r);
        pack.channels[ch].ema2 = chFilter[ch].ema2->update(r);
        pack.channels[ch].butterworth = chFilter[ch].butter->update(r);
        pack.channels[ch].median = chFilter[ch].med->update(r);
        pack.channels[ch].fftNotch = chFilter[ch].fft->update(r);
    }
    emit sigNewData(pack);
    AlarmManager::Instance().checkChannelData(pack);
    if (AppConfig::Instance().enableStorage) {
        DataStorage::Instance().writeRecord(pack);
    }
    PerfMonitor::Instance().recordFrameEnd();
}
