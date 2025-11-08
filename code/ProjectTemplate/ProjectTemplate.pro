TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle

SOURCES += \
        calendarview.cpp \
        main.cpp

HEADERS += \
    build/calendarview.h \
    calendarview.h

QT += widgets
