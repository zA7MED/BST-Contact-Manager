QT += widgets

CONFIG += c++17

TARGET = BST_Contact_Manager
TEMPLATE = app

INCLUDEPATH += include

HEADERS += \
    include/BST.h \
    include/MainWindow.h

SOURCES += \
    src/Main.cpp \
    src/MainWindow.cpp
