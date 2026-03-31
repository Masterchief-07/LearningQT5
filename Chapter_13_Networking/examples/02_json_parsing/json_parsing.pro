QT       += core
QT       -= gui

TARGET    = json_parsing
TEMPLATE  = app
CONFIG   += console c++11
CONFIG   -= app_bundle

SOURCES  += main.cpp \
            jsonparser.cpp

HEADERS  += jsonparser.h
