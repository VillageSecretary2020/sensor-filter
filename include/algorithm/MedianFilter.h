#ifndef MEDIANFILTER_H
#define MEDIANFILTER_H
#include "FilterInterface.h"
#include <vector>
class MedianFilter : public IFilter {
public:
  MedianFilter(int win = 30);
  void setWin(int w);
  float update(float raw) override;
  void reset() override;
  std::string name() const override;

private:
  std::vector<float> buf;
  int win_;
};
#endif