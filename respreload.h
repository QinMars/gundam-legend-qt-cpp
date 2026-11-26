#ifndef RESPRELOAD_H
#define RESPRELOAD_H
#include<QPixmap>
#include <QObject>
#include<QVector>
#include<Qtimer>
#include<QImage>
#include<QMap>
#include<QString>

class respreload : public QObject
{
    Q_OBJECT
public:
    explicit respreload(QObject *parent = nullptr);
    static QVector<QPixmap>imagCache;
    void startpreload();
static QMap<int, QString> roleImageMap;

signals:
    void preloadDone();
};

#endif // RESPRELOAD_H
