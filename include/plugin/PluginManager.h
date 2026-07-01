#ifndef PLUGINMGR_H
#define PLUGINMGR_H
#include "FilterPluginInterface.h"
#include <QMap>
#include <QObject>
#include <QPluginLoader>
class PluginManager : public QObject {
public:
  static PluginManager &Instance();
  void loadAll(const QString &dir);
  QStringList getNames() const;
  FilterPluginInterface *getPlugin(const QString &name);

private:
  PluginManager() = default;
  QMap<QString, FilterPluginInterface *> map;
};
#endif