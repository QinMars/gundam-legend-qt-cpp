#include "mainwindow.h"
#include"respreload.h"
#include <QApplication>
#include <QLocale>
#include <QTranslator>
#include<QApplication>



int main(int argc, char *argv[])
{
    //QCoreApplication::setAttribute(Qt::AA_UseSoftwareOpenGL);

    QApplication a(argc, argv);
    respreload loader;
    MainWindow w;

    QTranslator translator;
    const QStringList uiLanguages = QLocale::system().uiLanguages();
    for (const QString &locale : uiLanguages) {
        const QString baseName = "Sample1_" + QLocale(locale).name();
        if (translator.load(":/i18n/" + baseName)) {
            a.installTranslator(&translator);
            break;
        }
    }


    QObject::connect(&loader, &respreload::preloadDone,
                     &w, &MainWindow::show);

    // 5. 启动预加载
    loader.startpreload();



    qDebug()<<"24";

    return QCoreApplication::exec();
}
