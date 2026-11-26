#include "roleitem.h"
#include<QFont>
#include<QPainter>
#include<gamepage.h>

RoleItem::RoleItem(QObject *parent)
    : QObject(parent), QGraphicsPixmapItem(nullptr)
{
    // 关键：开启位置变化通知，否则动画不刷新
    setFlag(QGraphicsItem::ItemSendsGeometryChanges);
    hpText = new QGraphicsTextItem(this);
    hpText->setPos(0, -20); // 放在角色头顶上方
    hpText->setDefaultTextColor(Qt::white);
    hpText->setFont(QFont("微软雅黑", 8));

}

void RoleItem::initHp(int hp)
{
    initialhp = hp;
}

void RoleItem::setHp(int hp)
{
    itemhp = hp;
}

void RoleItem::setPower(int power){
    itempower=power;

}

void RoleItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    QGraphicsPixmapItem::paint(painter, option, widget);

    qreal w = 60;
    qreal h = 6;
    qreal x = -w/2;
    qreal y = -12;


    painter->fillRect(x, y, w, h, Qt::gray);

    // 血条
    qreal ratio = static_cast<qreal>(itemhp) / initialhp;
    if(ratio < 0) ratio = 0;
    if (ratio > 1) ratio = 1;
    painter->setBrush(Qt::red);
    painter->setPen(Qt::NoPen);
    painter->drawRect(x, y, w*ratio, h);

    // 气势条参数（在血条正下方，间距2像素）
    qreal sp_h = 4;          // 气势条高度（可以比血条矮一点）
    qreal sp_x = -w / 2;
    qreal sp_y = y+h + 2;  // 血条底部 + 2像素间距

    // 3. 气势条背景（比如深灰色）
    painter->fillRect(sp_x, sp_y, w, sp_h, Qt::gray);

    // 4. 画气势条（比如蓝色，你也可以改成Qt::cyan/Qt::yellow等）
    qreal sp_ratio = static_cast<qreal>(itempower) / 2;
    if (sp_ratio < 0) sp_ratio = 0;
    if (sp_ratio > 1) sp_ratio = 1;
    painter->setBrush(Qt::yellow);
    painter->setPen(Qt::NoPen);
    painter->drawRect(sp_x, sp_y, w * sp_ratio, sp_h);

}