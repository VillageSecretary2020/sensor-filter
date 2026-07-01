#ifndef FILTERINTERFACE_H
#define FILTERINTERFACE_H
#include "../utils/CommonDefs.h"
#include <string>

class IFilter {
public:
  virtual ~IFilter() = default;
  virtual float update(float raw) = 0;
  virtual void reset() = 0;
  virtual std::string name() const = 0;
};

class IZeroLock {
public:
  virtual ~IZeroLock() = default;
  virtual float lock(float val) = 0;
  virtual void reset() = 0;
};
#endif