#ifndef APPCONFIG_H
#define APPCONFIG_H
#include "../utils/CommonDefs.h"
#include <QSettings>
#include <QString>
class AppConfig{
public:
    static AppConfig& Instance();
    void load(const QString& path="config/app.ini");
    void save(const QString& path="config/app.ini");
    int udpPort;
    float emaAlpha, butterCutoff;
    int medWin, frameRate, maxPlotPoint;
    bool enableStorage;
    QString storagePath;
    int storageFlushMs;
    bool alarmEnable;
    float alarmThreshold;
    int alarmHoldCnt;
    bool perfMonitorEnable;
    int perfLogIntervalMs;
    QString pluginDir;
private:
    AppConfig()=default;
    AppConfig(const AppConfig&)=delete;
};
#endif
