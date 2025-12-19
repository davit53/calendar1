TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle

SOURCES += \
        alltasksview.cpp \
        calendarview.cpp \
        main.cpp \
        taskview.cpp \
        taskviewfactory.cpp

HEADERS += \
    alltasksview.h \
    autosaver.h \
    build/calendarview.h \
    calendarview.h \
    notification.h \
    notificationmanager.h \
    observable.h \
    observer.h \
    taskmanager.h \
    taskview.h \
    taskviewfactory.h

QT += widgets
