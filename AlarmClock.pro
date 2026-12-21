QT += core gui widgets

CONFIG += c++17

# your header includes windows.h (for Sleep and Beep), these two lines keep it from clashing with Qt
DEFINES += NOMINMAX WIN32_LEAN_AND_MEAN

TARGET = AlarmClock
TEMPLATE = app

SOURCES += main.cpp \
           mainwindow.cpp

HEADERS += alarmclock.h \
           mainwindow.h

FORMS += mainwindow.ui
