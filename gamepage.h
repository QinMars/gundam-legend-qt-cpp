#ifndef GAMEPAGE_H
#define GAMEPAGE_H
#include<mainwindow.h>
#include <QWidget>
#include<QTimer>
#include<QList>

namespace Ui {
class GamePage;
}

class GamePage : public QWidget
{
    Q_OBJECT

public:
    QTimer *fightTimer;


    explicit GamePage(QWidget *parent = nullptr);
    //想想需要什么成员。需要一个结构体：hp，速度，攻击力，被控制状态，嘲讽状态，免疫状态，属性，角色名，角色序号
    //需要出手顺序表，索敌方式，先手计算器
    //需要攻击函数(需要含有动画）→需要创建按键放置icon，以及资源文件带动画，并且能播放。
    struct hero{
        int hp=0;
        int speed=0;
        int controlled=0;
        int defend=0;
        int mock=0;
        int attack;
        int immune=0;
        QString name;
        int power=0;
        int arm1=0;//装备
        int arm2=0;
        QString inform;
        //virtual void attack()=0;
    };


    int mockx=0;
    int mocky=0;
    struct leftorder{int x;int y;};
    struct rightorder{int x;int y;};
    hero group[26];
    leftorder lo[10];
    rightorder ro[10];
    int MatrixA[3][6]={{0},{0},{0}};
    //attack函数某些内容可以简略，主要是结算hp-，可以调用这里结构体的攻击力数据，然后名字也可以调用，所以可以写出通用的句子。不用很多个if。
    void attack(int a,int b,int x,int y);//这里需要稍微改善一下，建议不要选用被攻击者的坐标，而是直接选用被攻击者的序号。
    //有一个问题就是，计算嘲讽需要涉及到嘲讽者的坐标，如果只传入嘲讽者的序号，那么无法实现坐标的比对。所以还得传入受击者的坐标。
    void Preset();
    void ltarget(int x,int type);
    void rtarget(int x,int type);
    bool first(int Matrix[3][6]);//可以顺带在这个函数里，创建按钮并设置图标。
    void updatepower();
    void setBattleMap(int Matrix[3][6]);
    void startbattle();//1表示胜利，2表示输
    int t=0;
    int u=0;
    bool c=0;
    bool countt=0;
    int result=0;//如果为1，胜利，为2失败
    int PowerMatrix[3][6]={{0},{0},{0}};
    int searchsmall(int y);
     ~GamePage();
private slots:
    void battletick();

signals:
    // 攻击信号，参数是攻击者ID和目标ID
    void attackSignal(int attackerId, int targetId,int damage,int targethp,int form);

    // 初始化血条用（刚创建角色时发）
    void sendInitHp(int roleId, int hp);

    // 战斗中更新血条用（扣血/加血时发）
    void sendUpdateHp(int roleId, int hp);

    void sentResult(int result);

    void sendPower(int Matrix[3][6]);

    void sendSitu(int Matrix[3][6]);
private:
    Ui::GamePage *ui;
};

#endif // GAMEPAGE_H
