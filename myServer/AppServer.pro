QT       += core gui network sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

QTPLUGIN += QPSQL

SOURCES += \
    apptcpclient.cpp \
    apptcpserver.cpp \
    appthread.cpp \
    dbconnector.cpp \
    main.cpp

HEADERS += \
    apptcpclient.h \
    apptcpserver.h \
    appthread.h \
    dbconnector.h

INCLUDEPATH+=D:\dlib-19.24\include

LIBS +=-L"D:\dlib-19.24\lib"
LIBS+=-ldlib
LIBS += -lmingw32
LIBS+=-lOle32
LIBS+=-lOleaut32
LIBS+=-lm
LIBS+= -ldinput8
LIBS+=-lcomctl32

LIBS+=-ldxguid
LIBS+= -ldxerr8
LIBS+=-luser32
LIBS+=-lgdi32
LIBS+=-lwinmm
LIBS+= -limm32
LIBS+= -lole32
LIBS+=-loleaut32
LIBS+=-lshell32
LIBS+= -lversion
LIBS+= -luuid

LIBS+=-lglut32
LIBS+=-lopengl32
LIBS+=-lglu32
LIBS+=-lgdi32
LIBS+=-lwinmm
LIBS += -lws2_32

INCLUDEPATH += D:\opencv\opencv\build\include

LIBS += D:\opencv\opencv-build\bin\libopencv_core454.dll
LIBS += D:\opencv\opencv-build\bin\libopencv_highgui454.dll
LIBS += D:\opencv\opencv-build\bin\libopencv_imgcodecs454.dll
LIBS += D:\opencv\opencv-build\bin\libopencv_imgproc454.dll
LIBS += D:\opencv\opencv-build\bin\libopencv_features2d454.dll
LIBS += D:\opencv\opencv-build\bin\libopencv_calib3d454.dll
LIBS += D:\opencv\opencv-build\bin\libopencv_objdetect454.dll
LIBS += D:\opencv\opencv-build\bin\libopencv_videoio454.dll
LIBS += D:\opencv\opencv-build\bin\libopencv_dnn454.dll

qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
