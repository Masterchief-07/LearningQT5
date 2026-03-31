QT       += core widgets

TARGET    = worker_thread
TEMPLATE  = app
CONFIG   += c++11
CONFIG   -= app_bundle

SOURCES  += main.cpp \
            worker.cpp

HEADERS  += worker.h
