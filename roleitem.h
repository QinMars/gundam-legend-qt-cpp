#ifndef ROLEITEM_H
#define ROLEITEM_H

#include <QObject>
#include<QPainter>
#include <QGraphicsPixmapItem>

// 双继承：支持动画 + 支持图形显示
class RoleItem : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT
    // 核心：让动画可以控制位置
    Q_PROPERTY(QPointF pos READ pos WRITE setPos)

public:
    explicit RoleItem(QObject *parent = nullptr);
    // 角色ID（对接你的逻辑序号）
    int roleId;
    int x;
    int y;
    void setHp(int Hp);
   void initHp(int hp);
    void setPower(int power);
    int itempower=0;
    int itemhp=0;
    int initialhp=1;
    QGraphicsTextItem* hpText;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;//啥意思
};

#endif // ROLEITEM_H