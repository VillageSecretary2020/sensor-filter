#ifndef EMA2FILTER_H
#define EMA2FILTER_H
#include "FilterInterface.h"
class Ema2Filter : public IFilter {
public:
  Ema2Filter(float a = 0.03f);
  void setAlpha(float a);
  float update(float raw) override;
  void reset() override;
  std::string name() const override;

private:
  float alpha_, y1_, y2_;
};
#endif