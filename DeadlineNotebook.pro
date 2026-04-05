QT += core widgets
CONFIG += c++17

TARGET = DeadlineNotebook
TEMPLATE = app

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    deadline_manager.cpp \
    edit_deadline_dialog.cpp

HEADERS += \
    mainwindow.h \
    deadline_manager.h \
    edit_deadline_dialog.h

RC_FILE = resources.rc