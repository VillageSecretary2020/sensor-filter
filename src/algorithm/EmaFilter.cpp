#include "include/algorithm/EmaFilter.h"
EmaFilter::EmaFilter(float a) : alpha_(a), last_(0) {}
void EmaFilter::setAlpha(float a) { alpha_ = a; }
float EmaFilter::update(float raw) {
  float out = alpha_ * raw + (1 - alpha_) * last_;
  last_ = out;
  return out;
}
void EmaFilter::reset() { last_ = 0; }
std::string EmaFilter::name() const { return "EMA one"; }
