#include "include/algorithm/ButterworthFilter.h"
#include <cmath>
ButterworthFilter::ButterworthFilter(float f) : cut_(f), d0(0), d1(0) {
  calcCoef();
}
void ButterworthFilter::setCutoff(float f) {
  cut_ = f;
  calcCoef();
}
void ButterworthFilter::calcCoef() {
  float pi = 3.1415926f;
  float w = 2 * pi * cut_ / Constants::SAMPLE_RATE;
  float k = tan(w / 2), k2 = k * k;
  b0 = k2;
  b1 = 2 * k2;
  b2 = k2;
  float denom = 1 + 2 * (k2 - 1) + (k2 - 2 * k + 1);
  a1 = 2 * (k2 - 1) / denom;
  a2 = (k2 - 2 * k + 1) / denom;
}
float ButterworthFilter::update(float raw) {
  float y = b0 * raw + d0;
  d0 = b1 * raw - a1 * y + d1;
  d1 = b2 * raw - a2 * y;
  return y;
}
void ButterworthFilter::reset() { d0 = d1 = 0; }
std::string ButterworthFilter::name() const { return "巴特沃斯二阶"; }