QT       += core gui widgets network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

# Qt 6 requires C++17 as a minimum (c++11 is rejected by qmake6).
lessThan(QT_MAJOR_VERSION, 6): CONFIG += c++11
greaterEqual(QT_MAJOR_VERSION, 6): CONFIG += c++17

CONFIG += highdpi

DEFINES += QT_DEPRECATED_WARNINGS
DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x050F00

SOURCES += \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    mainwindow.h

FORMS += \
    mainwindow.ui

# 删掉所有资源相关代码！
