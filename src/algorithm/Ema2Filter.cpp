#include "include/algorithm/Ema2Filter.h"
Ema2Filter::Ema2Filter(float a) : alpha_(a), y1_(0), y2_(0) {}
void Ema2Filter::setAlpha(float a) { alpha_ = a; }
float Ema2Filter::update(float raw) {
    double y1,y2;
    y1 = alpha_ * raw + (1 - alpha_) * y1_;
    y2 = alpha_ * y1 + (1 - alpha_) * y2_;
    y1_ = y1;
    y2_ = y2;
    return y2;
}
void Ema2Filter::reset() { y1_ = y2_ = 0; }
std::string Ema2Filter::name() const { return "EMA two"; }
