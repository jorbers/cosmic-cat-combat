QT += core gui widgets multimedia

HEADERS += \
    cat.h \
    clickabletextitem.h \
    forms.h \
    gameconfig.h \
    gamepage.h \
    gamescene.h \
    larry.h \
    loginwindow.h \
    mainwindow.h \
    pew.h \
    player.h \
    playermanager.h \
    setgame.h \
    signupwindow.h

SOURCES += \
    main.cpp \
    cat.cpp \
    forms.cpp \
    gamepage.cpp \
    gamescene.cpp \
    larry.cpp \
    loginwindow.cpp \
    mainwindow.cpp \
    pew.cpp \
    player.cpp \
    playermanager.cpp \
    setgame.cpp \
    signupwindow.cpp

FORMS += \
    forms.ui \
    gamepage.ui \
    mainwindow.ui \
    setgame.ui \
    loginwindow.ui \
    signupwindow.ui

RESOURCES += \
    resources.qrc

macx {
    QMAKE_MAC_SDK = macosx15.4
    QMAKE_MACOSX_DEPLOYMENT_TARGET = 14.0
    QMAKE_LFLAGS += -F$(HOME)/StubFrameworks -framework AGL
    QMAKE_LFLAGS += -Wl,-undefined,dynamic_lookup
}
