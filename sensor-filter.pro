QT += core gui network printsupport
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets
CONFIG += qt warn_on
TEMPLATE = app
TARGET = SensorFilterQt4

CONFIG += console

INCLUDEPATH += $$PWD/include
DESTDIR = $$PWD/bin

HEADERS += \
    include/utils/CommonDefs.h \
    include/utils/Error.h \
    include/data/ChannelData.h \
    include/algorithm/FilterInterface.h \
    include/algorithm/EmaFilter.h \
    include/algorithm/Ema2Filter.h \
    include/algorithm/ButterworthFilter.h \
    include/algorithm/MedianFilter.h \
    include/algorithm/FftNotchFilter.h \
    include/transport/UDPService.h \
    include/transport/UDPServiceImpl.h \
    include/service/DataParseService.h \
    include/service/DataProcessService.h \
    include/config/AppConfig.h \
    include/alarm/AlarmDef.h \
    include/alarm/AlarmManager.h \
    include/storage/DataStorage.h \
    include/plugin/FilterPluginInterface.h \
    include/plugin/PluginManager.h \
    include/perf/PerfDef.h \
    include/perf/PerfMonitor.h \
    include/ui/MainWindow.h \
    include/ui/ChannelWidget.h \
    3rdparty/qcustomplot/qcustomplot.h

SOURCES += \
    src/algorithm/EmaFilter.cpp \
    src/algorithm/Ema2Filter.cpp \
    src/algorithm/ButterworthFilter.cpp \
    src/algorithm/MedianFilter.cpp \
    src/algorithm/FftNotchFilter.cpp \
    src/transport/UDPServiceImpl.cpp \
    src/service/DataParseService.cpp \
    src/service/DataProcessService.cpp \
    src/config/AppConfig.cpp \
    src/alarm/AlarmManager.cpp \
    src/storage/DataStorage.cpp \
    src/plugin/PluginManager.cpp \
    src/perf/PerfMonitor.cpp \
    src/ui/MainWindow.cpp \
    src/ui/ChannelWidget.cpp \
    src/main.cpp \
    3rdparty/qcustomplot/qcustomplot.cpp

# 自动创建目录
#QMAKE_POST_LINK += mkdir -p config data plugins bin
