#ifndef BUTTERWORTH_H
#define BUTTERWORTH_H
#include "FilterInterface.h"
class ButterworthFilter : public IFilter {
public:
  ButterworthFilter(float cutoff = 10.0f);
  void setCutoff(float f);
  float update(float raw) override;
  void reset() override;
  std::string name() const override;

private:
  float b0, b1, b2, a1, a2, d0, d1, cut_;
  void calcCoef();
};
#endif