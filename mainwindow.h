#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QGraphicsScene>
#include <QGraphicsView>
#include<QGridLayout>
#include<QListWidget>
#include<QPushButton>
#include<gamewindow.h>
#include <QMap>
#include "roleitem.h"
#include<QLabel>
#include <QMediaPlayer>
#include <QAudioOutput>
#include"randomrunner.h"

// 前向声明 UI 类
namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void createPage1();
    void createPage2();
    void createPage3();//菜单页、闯关页、角色介绍页的初始化函数
    QStackedWidget *stackedWidget;//这是储存这三页的形式，使用stackedwidget，快速切换。
    QWidget* page1;
    QWidget* page2;
    QWidget* page3;//三个页的具体实例。
    QLabel* newImg;//高达传说logo的载体
    QWidget* centralWidget;
    QWidget* centralWidget2;//用来放置widget的载体
    QGridLayout* gridLayout;
    QGridLayout* gridLayout2;//闯关页中左右两个九宫格

    QListWidget* List;//选将列表
    QPushButton* btnList[9];
    QPushButton* btnList2[9];//九宫格中的角色载体

    int story=0;//记录闯关进度的变量
    int score=0;
    QLabel*speedtellerl;
    QLabel*speedtellerr;//展示速度
    QLabel*scoreteller;
    QLabel*informer;//关卡简要介绍
    int speedleft=0;//选将界面储存速度的变量
    int speedright=0;
    int chosenspeed;//记录操作者选中的角色的速度的变量
    int count;//记录操作者选中的角色个数的变量
    void goToPage1();
     void goToPage2();
    void goToPage3();//三个切换页面的接口

    void goToGamePage();//进入战斗的函数
     void Reset();//实现重新布阵
    QListWidgetItem* selecteditem;//记录操作者选中的角色的变量


    void ListItemClicked(QListWidgetItem* item);//当选将列表被点击时的事件函数
    void GridClicked();//当九宫格被点时的事件函数
    bool itemplaced;//记录选将是否已经被选中并放置过的变量
    bool gridplaced=0;//记录九宫格格子是否被放置过的变量
    int selecteditemid;//记录选中的角色的id
    int selectedgrid;//记录选中的格子的序号
    int Matrix[3][6];//记录选将界面得到的阵型的变量
    //void bonus(int Matrix[3][6]);
    void autoSetEnemy();
    void ResetEnemy(int result);//根据闯关进度自动更新敌阵内容的函数
    QMediaPlayer *mmusicPlayer;
    QAudioOutput *maudioOut;//播放音乐需要的变量

public slots:
    void bonus(int Matrix[3][6]);

    private:

    Ui::MainWindow *ui;
GameWindow *gameWindow;
    GamePage* gamePage;//类的实例
GamePage* r;
    QGraphicsScene *scene;//
    QGraphicsView *view;//游戏画面的载体
    //QMap<int, RoleItem*> roleItems;//可视化角色的数组
    RandomRunner* Runner;

    QFrame* createRoleRow(const QString& iconPath, const QString& name, const QString& skillInfo);//角色介绍页的制作

    //void initCoordinate();
    //void initBattleField();
    //void createRoleItem(int roleId, int row, int col);
};

#endif // MAINWINDOW_H