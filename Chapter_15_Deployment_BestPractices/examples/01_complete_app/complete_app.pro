QT += quick quickcontrols2
QT -= widgets

TARGET = complete_app
TEMPLATE = app
CONFIG += c++11

# For installers and performance testing, build Release and run windeployqt:
# CONFIG += release

SOURCES += main.cpp \
    contactmodel.cpp

HEADERS += contactmodel.h

RESOURCES += qml.qrc
