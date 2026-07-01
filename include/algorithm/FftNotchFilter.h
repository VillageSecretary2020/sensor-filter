#ifndef FFTNOTCH_H
#define FFTNOTCH_H
#include "FilterInterface.h"
#include <complex>
#include <vector>
using cpx = std::complex<float>;
class FftNotchFilter : public IFilter {
public:
  FftNotchFilter();
  float update(float raw) override;
  void reset() override;
  std::string name() const override;

private:
  std::vector<float> buf;
  int get50HzBin();
};
void FFT(std::vector<cpx> &x, bool inv);
#endif