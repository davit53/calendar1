TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle

# === Directory setup ===
CODE_DIR = $$PWD/../code

# === Include paths (for header lookup) ===
INCLUDEPATH += \
    $$CODE_DIR \
    $$CODE_DIR/core \
    $$CODE_DIR/controllers \
    $$CODE_DIR/data \
    $$CODE_DIR/ui

# === Source files ===
SOURCES += \
    calendarview.cpp \
    main.cpp \
    $$files($$CODE_DIR/*.cpp, true) \
    $$files($$CODE_DIR/core/*.cpp, true) \
    $$files($$CODE_DIR/controllers/*.cpp, true) \
    $$files($$CODE_DIR/data/*.cpp, true) \
    $$files($$CODE_DIR/ui/*.cpp, true)

# === Header files ===
HEADERS += \
    $$files($$CODE_DIR/*.h, true) \
    $$files($$CODE_DIR/core/*.h, true) \
    $$files($$CODE_DIR/controllers/*.h, true) \
    $$files($$CODE_DIR/data/*.h, true) \
    $$files($$CODE_DIR/ui/*.h, true) \
    calendarview.h

# === Extra / Resource files (visible in Qt Creator) ===
DISTFILES += \
    $$CODE_DIR/*.txt \
    $$CODE_DIR/*.md \
    $$CODE_DIR/*.csv \
    $$CODE_DIR/*.json \
    $$CODE_DIR/core/*.txt \
    $$CODE_DIR/controllers/*.txt \
    $$CODE_DIR/data/*.txt \
    $$CODE_DIR/ui/*.txt

QT += widgets
