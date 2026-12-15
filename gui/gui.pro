QT += core gui widgets
CONFIG += c++17

TARGET = board_games_gui

INCLUDEPATH += ../include

# Build directories
OBJECTS_DIR = build/obj
MOC_DIR = build/moc
RCC_DIR = build/rcc
UI_DIR = build/ui

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    ../src/gamefactory.cpp \
    ../src/inf-XO.cpp \
    ../src/numerical_tic_tac_toe.cpp \
    ../src/XO5.cpp \
    ../src/word_tic_tac_toe.cpp \
    ../src/obstacle_xo.cpp \
    ../src/memory_xo.cpp \
    ../src/misere.cpp \
    ../src/diamondXO.cpp \
    ../src/XO4.cpp \
    ../src/pyramid.cpp \
    ../src/Four-in-a-row.cpp \
    ../src/SU_Game.cpp

HEADERS += mainwindow.h
FORMS += mainwindow.ui
