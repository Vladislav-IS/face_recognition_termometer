QT       += core gui network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += \
    addempwindow.cpp \
    administration.cpp \
    editempwindow.cpp \
    main.cpp \
    authorization.cpp \
    observation.cpp \
    serverconnector.cpp

HEADERS += \
    addempwindow.h \
    administration.h \
    authorization.h \
    editempwindow.h \
    observation.h \
    serverconnector.h

FORMS += \
    administration.ui \
    authorization.ui \
    observation.ui

qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
