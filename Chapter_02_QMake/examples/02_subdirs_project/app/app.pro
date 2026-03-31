QT       += core
QT       -= gui

TARGET    = app
TEMPLATE  = app
CONFIG   += console c++11
CONFIG   -= app_bundle

INCLUDEPATH += ../utils
LIBS        += -L../utils -lutils

SOURCES  += main.cpp
