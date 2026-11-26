#ifndef GAMEWINDOW_H
#define GAMEWINDOW_H

#include "qmediaplayer.h"
#include <QWidget>
#include<roleitem.h>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGraphicsPixmapItem>
#include <QPropertyAnimation>
#include <QSequentialAnimationGroup>
#include <QMap>
#include<QQueue>
#include <QGraphicsTextItem>
#include <QPropertyAnimation>
#include <QFont>


class GamePage;
class GameWindow : public QWidget
{
    Q_OBJECT
public:
    explicit GameWindow(QWidget *parent = nullptr);
bool playerTurn = true;
    int Result=0;//记录单局游戏结果的变量
    int battleMap[3][6];//记录阵型数据的变量
void initRolehp(int id,int hp);//初始化可视化角色的血量
//void updateRolehp(int id,int hp);//更新可视化角色的血条，不用

QPointF gridLeft[3][3];
    QPointF gridRight[3][3];//可视化的九宫格阵型


    QMap<int, RoleItem*> roleItems;//可视化角色所在的数组
void setBattleMap(int map[3][6]);//设置阵型的函数

 void playAttackAnimation(int attackerId, int targetId,int damage,int targethp,int form);//播放动画函数
void updatePowerV(int Matrix[3][6]);

 QMediaPlayer *musicPlayer;
 QAudioOutput *audioOut;//播放音乐需要的变量


 struct AttackData {//攻击动画函数需要的参数，储存为结构体
     int attackerId=0;
     int targetId=0;
     int damage=0;
     int targethp;
     int form;
 };
 struct PowerData{
 int PowerMatrixVisual[3][6]={{0},{0},{0}};
 };

QQueue<AttackData> attackQueue;//将参数排成队列
QQueue<PowerData> powerQueue;

 void showresult(int result);//根据游戏结果弹窗

bool isPlayingAnimation = false;//用来控制动画的进行与结束，防止并行

void playNextAttack();//播放队列中的下一段攻击动画
void updateNextPower();

void showFloatingText(QPointF startPos,
                      const QString& text,
                      QColor color = Qt::white,
                      int fontSize = 16);//飘血函数

public slots:

void onAttackTriggered(int attackerId, int targetId,int damage,int targethp,int form);//收集gamepage发来的攻击参数
    void collectResult(int result);//收集gamepage发来的游戏结果
void clearVision();//检测到游戏界面关闭时，清理游戏界面的角色
    void onPowerTriggered(int Matrix[3][6]);
signals:
    void sendplay();


private:

    QGraphicsScene* scene;
    QGraphicsView* view;
//GamePage* gamePage;


    void initCoordinate();
    void createRoleItem(int roleId, int row, int col);//创建可视化角色


    RoleItem* attacker;
    RoleItem* target;//记录攻击动画中的攻击者、受击者的变量
    RoleItem* setitem;//记录初始化血量的对象的变量

protected:
    void closeEvent(QCloseEvent *event) override;//记录游戏界面关闭事件

};

#endif // GAMEWINDOW_H