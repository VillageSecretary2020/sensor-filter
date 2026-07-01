#include "include/plugin/PluginManager.h"
#include <QDir>
PluginManager &PluginManager::Instance()
{
  static PluginManager ins;
  return ins;
}
void PluginManager::loadAll(const QString &dir)
{
  QDir d(dir);
  QStringList libs = d.entryList(QStringList() << "*.so"
                                               << "*.dll",
                                 QDir::Files);
  for (auto &fn : libs)
  {
    QPluginLoader loader(d.filePath(fn));
    auto obj = loader.instance();
    if (!obj)
    {
      LOG_WARN(loader.errorString());
      continue;
    }
    FilterPluginInterface *plug = qobject_cast<FilterPluginInterface *>(obj);
    if (!plug)
      continue;
    map[plug->name()] = plug;
    LOG_INFO("load plugin:" + plug->name());
  }
}
QStringList PluginManager::getNames() const { return map.keys(); }
FilterPluginInterface *PluginManager::getPlugin(const QString &n)
{
  return map[n];
}