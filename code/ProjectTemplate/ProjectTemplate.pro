TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle

SOURCES += \
        build/calendarview.cpp \
        main.cpp

HEADERS += \
    build/calendarview.h

QT += widgets
