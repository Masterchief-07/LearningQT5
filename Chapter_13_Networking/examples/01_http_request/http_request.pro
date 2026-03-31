QT       += core network
QT       -= gui

TARGET    = http_request
TEMPLATE  = app
CONFIG   += console c++11
CONFIG   -= app_bundle

SOURCES  += main.cpp \
            httpclient.cpp

HEADERS  += httpclient.h
