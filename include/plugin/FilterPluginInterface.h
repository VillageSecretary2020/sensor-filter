#ifndef PLUGINIFACE_H
#define PLUGINIFACE_H
#include "../algorithm/FilterInterface.h"
#include <QString>
#define PLUGIN_IID "com.sensor.filter.v1"
class FilterPluginInterface {
public:
  virtual ~FilterPluginInterface() = default;
  virtual QString name() const = 0;
  virtual QString desc() const = 0;
  virtual IFilter *create() = 0;
  virtual void destroy(IFilter *) = 0;
};
Q_DECLARE_INTERFACE(FilterPluginInterface, PLUGIN_IID)
#endif