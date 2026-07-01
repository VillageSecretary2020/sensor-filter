#include "include/algorithm/MedianFilter.h"
#include <algorithm>
MedianFilter::MedianFilter(int w) : win_(w) { buf.reserve(w); }
void MedianFilter::setWin(int w) {
  win_ = w;
  buf.clear();
}
float MedianFilter::update(float raw) {
  buf.push_back(raw);
  if ((int)buf.size() > win_)
    buf.erase(buf.begin());
  std::vector<float> tmp = buf;
  std::sort(tmp.begin(), tmp.end());
  return tmp[tmp.size() / 2];
}
void MedianFilter::reset() { buf.clear(); }
std::string MedianFilter::name() const { return "MedianFilter"; }
