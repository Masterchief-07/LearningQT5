QT       += core
QT       -= gui

TARGET    = app
TEMPLATE  = app
CONFIG   += console c++11
CONFIG   -= app_bundle

INCLUDEPATH += ../mylib
LIBS        += -L../mylib -lmylib

SOURCES  += main.cpp
