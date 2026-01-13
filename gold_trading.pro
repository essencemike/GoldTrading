# Gold Trading Software - London Gold (XAU/USD) Trading Platform
# Qt 6.2+ Project Configuration

QT       += core gui network concurrent

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = GoldTrading
TEMPLATE = app

# Build settings
CONFIG += c++17
CONFIG += release

# Application information
VERSION = 1.0.0
QMAKE_TARGET_COMPANY = "Gold Trading Platform"
QMAKE_TARGET_PRODUCT = "London Gold Trading Software"
QMAKE_TARGET_DESCRIPTION = "Cross-platform London Gold (XAU/USD) Trading Platform with MT5 Integration"
QMAKE_TARGET_COPYRIGHT = "Copyright (C) 2026"

# Source files
SOURCES += \
    main.cpp \
    src/core/application.cpp \
    src/mt5/mt5connector.cpp \
    src/ui/mainwindow.cpp \
    src/ui/quickoperationpanel.cpp \
    src/ui/statisticspanel.cpp \
    src/ui/positionpanel.cpp \
    src/ui/pendingorderdialog.cpp \
    src/ui/logindialog.cpp \
    # src/stats/dailystats.cpp \
    # src/analysis/analysisengine.cpp \
    # src/analysis/supportresistanceanalyzer.cpp

# Header files
HEADERS += \
    src/core/application.h \
    src/mt5/mt5connector.h \
    src/mt5/types.h \
    src/ui/mainwindow.h \
    src/ui/quickoperationpanel.h \
    src/ui/statisticspanel.h \
    src/ui/positionpanel.h \
    src/ui/pendingorderdialog.h \
    src/ui/logindialog.h \
    # src/stats/dailystats.h \
    # src/analysis/analysisengine.h \
    # src/analysis/supportresistanceanalyzer.h \
    # src/analysis/types.h

# UI files (not used - interfaces created programmatically)
# FORMS += \
#    src/ui/mainwindow.ui \
#    src/ui/quickoperationpanel.ui \
#    src/ui/statisticspanel.ui \
#    src/ui/positionpanel.ui \
#    src/ui/pendingorderdialog.ui

# Resource files
RESOURCES += \
    resources/resources.qrc

# Include paths
INCLUDEPATH += \
    src/core \
    src/mt5 \
    src/ui \
    # src/stats \
    # src/analysis

# Build directory
MOC_DIR = build/moc
OBJECTS_DIR = build/obj
RCC_DIR = build/rcc
UI_DIR = build/ui

# System libraries
LIBS += -lpthread

# MT5 API integration (placeholder - will be configured based on actual MT5 installation)
# LIBS += -L/path/to/mt5/api/lib -lMetaTrader5
# INCLUDEPATH += /path/to/mt5/api/include
