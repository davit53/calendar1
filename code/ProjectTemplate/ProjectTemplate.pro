TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle

SOURCES += \
        alltasksview.cpp \
        calendarview.cpp \
        #main.cpp \
        notificationmanager.cpp \
        notificationwindow.cpp \
        taskview.cpp \
        taskviewfactory.cpp \
        tst_addtasknotifiesobservers.cpp \
        tst_singletonreturnssameinstance.cpp

HEADERS += \
    alltasksview.h \
    autosaver.h \
    build/calendarview.h \
    calendarview.h \
    mockobserver.h \
    notification.h \
    notificationmanager.h \
    notificationwindow.h \
    observable.h \
    observer.h \
    taskmanager.h \
    taskview.h \
    taskviewfactory.h

QT += widgets
INCLUDEPATH += /opt/homebrew/include
LIBS += -L/opt/homebrew/lib -lgtest -lgmock -lgtest_main
