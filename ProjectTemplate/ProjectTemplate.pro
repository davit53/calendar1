TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt

CORE_DIR = $$PWD/../core
CODE_DIR = $$PWD/../code
INCLUDEPATH += $$CORE_DIR $$CODE_DIR

SOURCES += \
    main.cpp \
    $$files($$CORE_DIR/*.cpp) \
    $$files($$CODE_DIR/*.cpp)

HEADERS += \
    $$files($$CORE_DIR/*.h) \
    $$files($$CODE_DIR/*.h)
