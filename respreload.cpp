#include "respreload.h"
#include<QPixmap>
#include <QObject>
#include<QVector>
#include<Qtimer>
#include<QImage>
#include<QDebug>
QVector<QPixmap>respreload::imagCache;
QMap<int, QString>respreload::roleImageMap;

respreload::respreload(QObject *parent)
    : QObject{parent}
{}

void respreload::startpreload(){
    imagCache.clear();
    QStringList pathList={
        ":/1exia.png",
        ":/2freedom.png",
        ":/3RX78.png",
        ":/4Nu.png",
        ":/5SF.png",
        ":/600Q.png",
        ":/7unicorn.png",
        ":/8levi.png",
        ":/900R.png",
        ":/10Wing.png",
        ":/11Justice.png",
        ":/12Z.png",
        ":/13ReBorn.png",
        ":/14Epeon.png",
        ":/15Astrea.png",
        ":/16O.png",
        ":/17Xunlei.png",
        ":/18Shenyi.png",
        ":/19HiNiu.png",
        ":/20Sazabi.png",
        ":/21Strike.png",
        ":/22.png",
        ":/23HYD.png",
        ":/24empty.png",
        ":/25Shadili.png"
    };

    roleImageMap = {
        {0,""},
        {13, ":/IStx.jpg"},
        {14, ":/Epeontx.jpg"},
        {15, ":/Astreatx.jpg"},
        {16, ":/Otx.jpg"},
        {17, ":/Xunleitx.jpg"},
        {18, ":/Shenyitx.jpg"},
        {19, ":/HiNiutx.jpg"},
        {20, ":/Sazabitx.jpg"},
        {21, ":/Striketx.jpg"},//没有强袭
        {22, ":/XinAnzhoutx.jpg"},//没有新安洲
        {23, ":/Hydtx.jpg"},
        {25, ":/Shadilitx.jpg"},
       //明天需要删除资源文件里冗余的文件，并补充新安洲、强袭高达、刹帝利的效果。
    };



   for(const QString &path: pathList){
        QImage originImg(path);
        QImage scaleImg=originImg.scaled(140, 210, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        imagCache.append(QPixmap::fromImage(scaleImg));

    }
    emit preloadDone();
    qDebug()<<"done";
}