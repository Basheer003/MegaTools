#-------------------------------------------------
#
# Project created by QtCreator 2025-06-26T22:29:18
#
#-------------------------------------------------
QT += core gui widgets

CONFIG += c++17

TARGET = MegaTools
VERSION = 1.1.0

# Inject version as a compile-time macro (single source of truth)
DEFINES += APP_VERSION=\\\"$$VERSION\\\"

# Project sources, headers
SOURCES += \
    main.cpp \
    mainwindow.cpp \
    tools/textconvertertool.cpp \
    tools/hashingtool.cpp \
    tools/numberbasetool.cpp \
    tools/timestamptool.cpp \
    tools/jsontool.cpp \
    tools/colorconvertertool.cpp \
    tools/regextool.cpp \
    tools/uuidtool.cpp \
    tools/loremipsumtool.cpp

HEADERS += \
    mainwindow.h \
    tools/textconvertertool.h \
    tools/hashingtool.h \
    tools/numberbasetool.h \
    tools/timestamptool.h \
    tools/jsontool.h \
    tools/colorconvertertool.h \
    tools/regextool.h \
    tools/uuidtool.h \
    tools/loremipsumtool.h

# Resources
RESOURCES += resources.qrc

# For Windows: link the icon and manifest file
win32 {
    RC_FILE = app.rc
}

# --- Build Directory Configuration ---
# Get rid of auto-generated debug/release folders in project root
CONFIG -= debug_and_release debug_and_release_target

# Define a root build directory
BUILD_DIR = $$_PRO_FILE_PWD_/build

# Set custom output directories based on build type
CONFIG(debug, debug|release) {
    DESTDIR = $$BUILD_DIR/debug
} else {
    DESTDIR = $$BUILD_DIR/release
}

# Ensure the build directory exists
!exists($$BUILD_DIR) {
    message("Creating build directory")
    system(mkdir $$BUILD_DIR)
}

# Set intermediate file directories
OBJECTS_DIR = $$DESTDIR/.obj
MOC_DIR = $$DESTDIR/.moc
RCC_DIR = $$DESTDIR/.qrc
UI_DIR = $$DESTDIR/.ui
