#include "include/config/AppConfig.h"
#include <QDir>
void AppConfig::load(const QString& path){
    QDir d("config");
    if(!d.exists()) d.mkdir(".");
    // Qt4.2 构造直接传文件路径，无setFileName
    QSettings set(path, QSettings::IniFormat);

    set.beginGroup("Network");
    udpPort = set.value("udpPort",5060).toInt();
    set.endGroup();

    set.beginGroup("Filter");
    emaAlpha = set.value("emaAlpha",0.03).toFloat();
    butterCutoff = set.value("butterCutoff",10.0).toFloat();
    medWin = set.value("medWin",30).toInt();
    frameRate = set.value("frameRate",10).toInt();
    maxPlotPoint = set.value("maxPlotPoint",500).toInt();
    set.endGroup();

    set.beginGroup("Storage");
    enableStorage = set.value("enableStorage",false).toBool();
    storagePath = set.value("storagePath","./data").toString();
    storageFlushMs = set.value("flushMs",1000).toInt();
    set.endGroup();

    set.beginGroup("Alarm");
    alarmEnable = set.value("alarmEnable",true).toBool();
    alarmThreshold = set.value("threshold",100.0).toFloat();
    alarmHoldCnt = set.value("holdCnt",20).toInt();
    set.endGroup();

    set.beginGroup("Performance");
    perfMonitorEnable = set.value("enable",true).toBool();
    perfLogIntervalMs = set.value("logInterval",2000).toInt();
    set.endGroup();

    set.beginGroup("Plugin");
    pluginDir = set.value("pluginDir","./plugins").toString();
    set.endGroup();
}

void AppConfig::save(const QString& path){
    QSettings set(path, QSettings::IniFormat);

    set.beginGroup("Network");
    set.setValue("udpPort",udpPort);
    set.endGroup();

    set.beginGroup("Filter");
    set.setValue("emaAlpha",emaAlpha);
    set.setValue("butterCutoff",butterCutoff);
    set.setValue("medWin",medWin);
    set.setValue("frameRate",frameRate);
    set.setValue("maxPlotPoint",maxPlotPoint);
    set.endGroup();

    set.beginGroup("Storage");
    set.setValue("enableStorage",enableStorage);
    set.setValue("storagePath",storagePath);
    set.setValue("flushMs",storageFlushMs);
    set.endGroup();

    set.beginGroup("Alarm");
    set.setValue("alarmEnable",alarmEnable);
    set.setValue("threshold",alarmThreshold);
    set.setValue("holdCnt",alarmHoldCnt);
    set.endGroup();

    set.beginGroup("Performance");
    set.setValue("enable",perfMonitorEnable);
    set.setValue("logInterval",perfLogIntervalMs);
    set.endGroup();

    set.beginGroup("Plugin");
    set.setValue("pluginDir",pluginDir);
    set.endGroup();
    set.sync();
}

AppConfig& AppConfig::Instance(){
    static AppConfig ins;
    return ins;
}
