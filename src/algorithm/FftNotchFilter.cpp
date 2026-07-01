#include "include/algorithm/FftNotchFilter.h"
#include <cmath>
void FFT(std::vector<cpx> &x, bool inv) {
  int n = x.size();
  for (int i = 1, j = 0; i < n; i++) {
    int bit = n >> 1;
    for (; j & bit; bit >>= 1)
      j ^= bit;
    j ^= bit;
    if (i < j)
      std::swap(x[i], x[j]);
  }
  for (int len = 2; len <= n; len <<= 1) {
    float ang = 2 * 3.1415926f / len * (inv ? -1 : 1);
    cpx wlen(cos(ang), sin(ang));
    for (int i = 0; i < n; i += len) {
      cpx w(1);
      for (int j = 0; j < len / 2; j++) {
        cpx u = x[i + j], v = x[i + j + len / 2] * w;
        x[i + j] = u + v;
        x[i + j + len / 2] = u - v;
        w *= wlen;
      }
    }
  }
  if (inv)
    for (auto &a : x)
      a /= n;
}
FftNotchFilter::FftNotchFilter() { buf.reserve(Constants::FFT_WIN_SIZE); }
int FftNotchFilter::get50HzBin() {
  float step = (float)Constants::SAMPLE_RATE / Constants::FFT_WIN_SIZE;
  return round(Constants::POWER_FREQ / step);
}
float FftNotchFilter::update(float raw) {
  buf.push_back(raw);
  while (buf.size() > Constants::FFT_WIN_SIZE)
    buf.erase(buf.begin());
  std::vector<cpx> fft(Constants::FFT_WIN_SIZE, cpx(0, 0));
  for (int i = 0; i < (int)buf.size(); i++)
    fft[i] = buf[i];
  FFT(fft, false);
  int b = get50HzBin();
  fft[b] = cpx(0, 0);
  fft[2 * b] = cpx(0, 0);
  fft[3 * b] = cpx(0, 0);
  FFT(fft, true);
  return fft[buf.size() - 1].real();
}
void FftNotchFilter::reset() { buf.clear(); }
std::string FftNotchFilter::name() const { return "FFT工频陷波"; }
