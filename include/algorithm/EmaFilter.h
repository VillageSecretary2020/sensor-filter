#ifndef EMAFILTER_H
#define EMAFILTER_H
#include "FilterInterface.h"

class EmaFilter : public IFilter {
public:
  EmaFilter(float alpha = 0.03f);
  void setAlpha(float a);
  float update(float raw) override;
  void reset() override;
  std::string name() const override;

private:
  float alpha_;
  float last_;
};
#endif