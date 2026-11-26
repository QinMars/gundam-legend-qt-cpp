QT += widgets
QT += multimedia multimediawidgets
QT += multimedia
CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    gamepage.cpp \
    gamewindow.cpp \
    main.cpp \
    mainwindow.cpp \
    randomrunner.cpp \
    respreload.cpp \
    roleitem.cpp

HEADERS += \
    gamepage.h \
    gamewindow.h \
    mainwindow.h \
    randomrunner.h \
    respreload.h \
    roleitem.h

FORMS += \
    gamepage.ui \
    gamewindow.ui \
    mainwindow.ui \
    randomrunner.ui

TRANSLATIONS += \
    Sample1_zh_CN.ts
CONFIG += lrelease
CONFIG += embed_translations

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    ../../../../../D:/ResourceMusic/UVERworld - 儚くも永久のカナシ.mp3.mp3 \
    ../untitled/icon/Adventure.png \
    ../untitled/icon/Training.png \
    ../untitled/icon/background.jpg \
    ../untitled/icon/book.png \
    ../untitled/icon/boss.png \
    ../untitled/icon/ciyuan.jpg \
    ../untitled/icon/longyan.png \
    ../untitled/icon/wudi.png

RESOURCES += \
    ../../../../../D:/ResourceMusic/Music.qrc \
    ../../../../../D:/ResourceMusic/Music.qrc \
    ../music.qrc \
    ../untitled/icon/PhotoResource.qrc \
    ../untitled/icon/icon.qrc \
    ../untitled/image/imagee.qrc \
    ../vedio.qrc
