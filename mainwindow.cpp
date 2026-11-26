#include "mainwindow.h"
#include "gamepage.h"
#include "ui_mainwindow.h"
#include<QPushButton>
#include <QMainWindow>
#include <QStackedWidget> // 页面切换核心
#include <QWidget>
#include<QListWidget>
#include<QGridLayout>
#include<QMessageBox>
#include<QDebug>
#include<QTimer>
#include<QLabel>
#include <QMediaPlayer>
#include <QAudioOutput>
#include"randomrunner.h"
#include<respreload.h>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setWindowTitle("高达传说");
    this->setFixedSize(1279,718);
    this->setStyleSheet(R"(
    QMainWindow, QWidget#centralwidget {
        background-image: url(:/background.jpg);
        background-repeat: no-repeat;
        background-position: center;
    }
)");
    Runner=new RandomRunner;

    r= new GamePage;
   r->Preset();

    mmusicPlayer = new QMediaPlayer(this);
    maudioOut = new QAudioOutput(this);

    // 绑定播放器和音频输出
    mmusicPlayer->setAudioOutput(maudioOut);



    mmusicPlayer->setSource(QUrl("qrc:/Sample1/Music2/ABC.mp3"));

    // 设置音量 0~1
    maudioOut->setVolume(0.4);

    // 开始播放
    mmusicPlayer->play();

    connect(mmusicPlayer, &QMediaPlayer::mediaStatusChanged, this, [=](QMediaPlayer::MediaStatus s){
        if(s == QMediaPlayer::EndOfMedia) {
            mmusicPlayer->play();
        }
    });

    stackedWidget=new QStackedWidget(this);
setCentralWidget(stackedWidget);


    createPage1();
createPage2();
    createPage3();
    stackedWidget->setCurrentIndex(0);//默认显示第0个界面（page1）



    //在page2实现放置精灵的代码
    //做一个九宫格表格，做一个放item的列表，做那个点击，并且关联槽函数。





}

void MainWindow::createPage1(){//开始界面

    page1=new QWidget;

    QLabel* newImg = new QLabel(page1);
    // 加载资源里的图片
    QPixmap pix(":/Title.jpg");
    newImg->setPixmap(pix);
    // 设置大小和位置 x,y,宽,高
    newImg->setGeometry(400,-10,400,300);
    // 自适应缩放
    newImg->setScaledContents(true);

    //page1->setStyleSheet("background-color: #E3F2FD;"); // 浅蓝背景
    QPushButton *btnGo2=new QPushButton("闯关",page1);

    QPushButton *btnGo3=new QPushButton("角色介绍",page1);

    btnGo2->setGeometry(500,400,200,50);

    btnGo3->setGeometry(500,500,200,50);

    connect(btnGo3,&QPushButton::clicked,this,&MainWindow::goToPage3);

    connect(btnGo2,&QPushButton::clicked,this,&MainWindow::goToPage2);

     // QPushButton *btn = new QPushButton("点击我", page1);
    // 2. 调整位置、大小
    //btn->setGeometry(300, 500, 100, 50);  // x, y, 宽, 高

    // 3. 其他常用设置
    //btn->setText("BossFight");   // 修改文字
    //btn->setEnabled(true);      // 是否可点击
    //btn->setStyleSheet("color:red;"); // 样式

    btnGo2->setStyleSheet(R"(
QPushButton {
            background-color: #80E57373;
            color: white;
            border: none;
            border-radius: 30px;
            font-size: 14px;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: #D96666;
        }
        QPushButton:pressed {
            background-color: #C95757;
        }
    )");

    btnGo3->setStyleSheet(R"(
QPushButton {
    background-color: #8081B4E8;
    color: white;
    border: none;
    border-radius: 30px;
    font-size: 14px;
    font-weight: bold;
}
QPushButton:hover {
    background-color: #699FD6;
}
QPushButton:pressed {
    background-color: #5289BF;
}
    )");





    stackedWidget->addWidget(page1);
}

void MainWindow::createPage2()
{//boss战的页面

    page2 = new QWidget;
   //page2->setStyleSheet("background-color: #FFEBEE;"); // 浅红背景
    speedtellerl=new QLabel(page2);
     speedtellerr=new QLabel(page2);
    scoreteller=new QLabel(page2);
    informer=new QLabel(page2);
    speedtellerl->setGeometry(200, 20, 200, 30); // 固定位置：x=20,y=20,宽200,高30
    speedtellerr->setGeometry(800, 20, 200, 30); // 固定位置：x=20,y=20,宽200,高30
    scoreteller->setGeometry(800,350,200,30);
    informer->setGeometry(800,300,400,100);
    scoreteller->setText("score:"+QString::number(0));
    informer->setText("第一关：boss战，打败8万血量的再生高达");
    speedtellerl->setText("速度："+QString::number(0));
speedtellerr->setText("速度："+QString::number(2400));

    speedtellerl->setStyleSheet("color: green; background: black; font-size:14px;");
    speedtellerr->setStyleSheet("color: red; background: black; font-size:14px;");
scoreteller->setStyleSheet("color: blue;font-size:14px;");


    // 按钮：回页面1
    QPushButton *btnGo1 = new QPushButton("GoBack", page2);
    btnGo1->setGeometry(125, 500, 100, 50);

    QPushButton *btnStart=new QPushButton("Start",page2);
    btnStart->setGeometry(500,500,100,50);

    QPushButton *btnReset=new QPushButton("重新布阵",page2);
btnReset->setGeometry(250, 500, 100, 50);
    QPushButton *btnCheck=new QPushButton("角色介绍",page2);
    btnCheck->setGeometry(375, 500, 100, 50);

    btnGo1->setStyleSheet(R"(
QPushButton {
    background-color: #80F7C978;
    color: #333333;
    border: none;
    border-radius: 30px;
    font-size: 14px;
    font-weight: bold;
}
QPushButton:hover {
    background-color: #EEBA62;
}
QPushButton:pressed {
    background-color: #EEBA62;
}
)");

btnStart->setStyleSheet(R"(
QPushButton {
    background-color: #80F7C978;
    color: #333333;
    border: none;
    border-radius: 30px;
    font-size: 14px;
    font-weight: bold;
}
QPushButton:hover {
    background-color: #EEBA62;
}
QPushButton:pressed {
    background-color: #EEBA62;
}
)");

    btnReset->setStyleSheet(R"(
QPushButton {
    background-color: #80F7C978;
    color: #333333;
    border: none;
    border-radius: 30px;
    font-size: 14px;
    font-weight: bold;
}
QPushButton:hover {
    background-color: #EEBA62;
}
QPushButton:pressed {
    background-color: #EEBA62;
}
)");

btnCheck->setStyleSheet(R"(
QPushButton {
    background-color: #80F7C978;
    color: #333333;
    border: none;
    border-radius: 30px;
    font-size: 14px;
    font-weight: bold;
}
QPushButton:hover {
    background-color: #EEBA62;
}
QPushButton:pressed {
    background-color: #EEBA62;
}
)");


    for(int i=0;i<3;i++){
        for(int j=0;j<6;j++)
            Matrix[i][j]=0;
    }
    //初始化头函数中的矩阵
    centralWidget = new QWidget(page2);//创建窗口
    centralWidget2 = new QWidget(page2);
centralWidget2->move(600, 0);
    gridLayout = new QGridLayout(centralWidget);//创建网格

    gridLayout->setSpacing(10);//设置间隔

    gridLayout->setContentsMargins(180, 60, 20, 20);//设置与窗口边缘的间距

    gridLayout2 = new QGridLayout(centralWidget2);//创建网格

    gridLayout2->setSpacing(10);//设置间隔

    gridLayout2->setContentsMargins(180, 60, 20, 20);//设置与窗口边缘的间距


    count=0;

    int index = 0;
    for(int col = 2; col >-1; col--)    // 3列
    {
        for(int row = 0; row < 3; row++)// 3行
        {
            // 创建按钮
            btnList[index] = new QPushButton(page2);
btnList[index]->setStyleSheet("background-color: black; color: white;");
            // 设置按钮文字（1-9）
            btnList[index]->setText(QString::number(index+1));//将九宫格文本设置为阵型序号
            btnList[index]->setProperty("occupied",false);//设置一个变量，表示九宫格格子是否被占据
            btnList[index]->setProperty("herospeed",0);
            btnList[index]->setProperty("heroid",0);
            btnList[index]->setObjectName(QString::number(index+1));//将九宫格的物品名字设置为阵型序号
            // 设置按钮最小大小，避免太小
            btnList[index]->setMinimumSize(80, 80);

             connect(btnList[index], &QPushButton::clicked, this, &MainWindow::GridClicked);//表示联系九宫格被按与对应槽函数

            // ===================== 核心：添加到网格布局 =====================
            // 参数：控件, 行号, 列号, 占用行数, 占用列数
            gridLayout->addWidget(btnList[index], row, col, 1, 1);
            connect(btnList[index],&QPushButton::clicked, this, [=](){
                qDebug() << "点击了第" << index+1 << "个格子";
            });

            index++;
        }
    }// 5. 循环创建 3x3 九宫格按钮

    int indexx = 0;
    for(int col = 0; col <3; col++)    // 3列
    {
        for(int row = 0; row < 3; row++)// 3行
        {
            // 创建按钮
            btnList2[indexx] = new QPushButton(page2);
            btnList2[indexx]->setStyleSheet("background-color: black; color: white;");
            // 设置按钮文字（1-9）
            btnList2[indexx]->setText(QString::number(indexx+1));//将九宫格文本设置为阵型序号
            btnList2[indexx]->setProperty("occupied",false);//设置一个变量，表示九宫格格子是否被占据
            btnList2[indexx]->setProperty("herospeed",0);
            btnList2[indexx]->setProperty("heroid",0);
            btnList2[indexx]->setObjectName(QString::number(indexx+1+10));//将九宫格的物品名字设置为阵型序号
            // 设置按钮最小大小，避免太小
            btnList2[indexx]->setMinimumSize(80, 80);

            //connect(btnList[index2], &QPushButton::clicked, this, &MainWindow::GridClicked);//表示联系九宫格被按与对应槽函数

            // ===================== 核心：添加到网格布局 =====================
            // 参数：控件, 行号, 列号, 占用行数, 占用列数
            gridLayout2->addWidget(btnList2[indexx], row, col, 1, 1);
           /* connect(btnList[index],&QPushButton::clicked, this, [=](){
                qDebug() << "点击了第" << index+1 << "个格子";
            });*/

            indexx++;
        }
    }// 5. 循环创建 3x3 九宫格按钮

    if(story==0){btnList2[4]->setIcon(QIcon(":/IStx.jpg"));btnList2[4]->setIconSize(QSize(64,64));Matrix[1][4]=13;
    btnList2[4]->setToolTip(r->group[13].name+"\n"+r->group[13].inform);
    btnList2[4]->setToolTipDuration(0);
    }


    List = new QListWidget(page2);
    List->setGeometry(460,100,300,300);
    List->setFixedWidth(230);
    List->setViewMode(QListView::IconMode);
    List->setWrapping(true);
    List->setSpacing(40);
    List->setDragEnabled(false);

    QListWidgetItem *item1 = new QListWidgetItem("Exia", List);//给列表中每个元素设置数据一：序号，数据二：是否已经被选取。UserRole
    item1->setData(Qt::UserRole, 1);//表示序号
    item1->setData(Qt::UserRole + 1, false);//表示是否被选取过
    item1->setData(Qt::UserRole+2,600);
    QListWidgetItem *item2 = new QListWidgetItem("自由", List);
    item2->setData(Qt::UserRole, 2);
    item2->setData(Qt::UserRole + 1, false);
    item2->setData(Qt::UserRole+2,600);
    QListWidgetItem *item3 = new QListWidgetItem("元祖", List);
    item3->setData(Qt::UserRole, 3);
    item3->setData(Qt::UserRole + 1, false);
    item3->setData(Qt::UserRole+2,350);

    QListWidgetItem *item4 = new QListWidgetItem("牛", List);
    item4->setData(Qt::UserRole, 4);
    item4->setData(Qt::UserRole + 1, false);
    item4->setData(Qt::UserRole+2,300);

    QListWidgetItem *item5 = new QListWidgetItem("强袭自由", List);
    item5->setData(Qt::UserRole, 5);
    item5->setData(Qt::UserRole + 1, false);
    item5->setData(Qt::UserRole+2,300);

    QListWidgetItem *item6 = new QListWidgetItem("00q", List);
    item6->setData(Qt::UserRole, 6);
    item6->setData(Qt::UserRole + 1, false);
    item6->setData(Qt::UserRole+2,400);

    QListWidgetItem *item7 = new QListWidgetItem("独角兽", List);
    item7->setData(Qt::UserRole, 7);
    item7->setData(Qt::UserRole + 1, false);
    item7->setData(Qt::UserRole+2,350);

    QListWidgetItem *item8 = new QListWidgetItem("利威尔", List);
    item8->setData(Qt::UserRole, 8);
    item8->setData(Qt::UserRole + 1, false);
    item8->setData(Qt::UserRole+2,500);

    QListWidgetItem *item9 = new QListWidgetItem("00r", List);
    item9->setData(Qt::UserRole, 9);
    item9->setData(Qt::UserRole + 1, false);
    item9->setData(Qt::UserRole+2,550);

    QListWidgetItem *item10 = new QListWidgetItem("飞翼", List);
    item10->setData(Qt::UserRole, 10);
    item10->setData(Qt::UserRole + 1, false);
    item10->setData(Qt::UserRole+2,500);

    QListWidgetItem *item11 = new QListWidgetItem("正义", List);
    item11->setData(Qt::UserRole, 11);
    item11->setData(Qt::UserRole + 1, false);
    item11->setData(Qt::UserRole+2,400);

    QListWidgetItem *item12 = new QListWidgetItem("Z", List);
    item12->setData(Qt::UserRole, 12);
    item12->setData(Qt::UserRole + 1, false);
    item12->setData(Qt::UserRole+2,400);





    connect(List, &QListWidget::itemClicked,
            this, &MainWindow::ListItemClicked);//表示关联列表元素被点，以及对应的槽函数

    connect(btnStart,&QPushButton::clicked,this,&MainWindow::goToGamePage);

    connect(btnGo1, &QPushButton::clicked, this, &MainWindow::goToPage1);

    connect(btnReset,&QPushButton::clicked,this,&MainWindow::Reset);
    connect(btnCheck,&QPushButton::clicked,this,&MainWindow::goToPage3);


    stackedWidget->addWidget(page2);








}

void MainWindow::createPage3(){
    page3=new QWidget;

    QVBoxLayout *mainLayout = new QVBoxLayout(page3);
    mainLayout->setContentsMargins(0,0,0,0);
    QPushButton* GoBack=new QPushButton(page3);
    QPushButton* GoFight=new QPushButton(page3);
    GoFight->setText("前往战斗");
    GoFight->setFixedSize(60,60);
    GoFight->setStyleSheet(R"(
        QPushButton {
            background-color: #2196F3;
            color: white;
            border: none;
            border-radius: 30px; /* 关键：等于宽高的一半，变成圆形 */
            font-size: 14px;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: #1976D2;
        }
        QPushButton:pressed {
            background-color: #0D47A1;
        }
    )");

    GoBack->setText("返回"); // 也可以用图标 setIcon()
    GoBack->setFixedSize(60, 60); // 圆形按钮大小
    GoBack->setStyleSheet(R"(
        QPushButton {
            background-color: #2196F3;
            color: white;
            border: none;
            border-radius: 30px; /* 关键：等于宽高的一半，变成圆形 */
            font-size: 14px;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: #1976D2;
        }
        QPushButton:pressed {
            background-color: #0D47A1;
        }
    )");

    GoBack->setGeometry(1000,600,60,60);
    GoFight->setGeometry(1000,520,60,60);

    // 5. 让按钮始终悬浮在最上层（防遮盖）


    connect(GoBack,&QPushButton::clicked, page3, [=](){
        goToPage1();
    });
    connect(GoFight,&QPushButton::clicked,page3,[=](){
goToPage2();
    });

    // ======================
    // 滚动区域（关键！）
    // ======================
    QScrollArea *scrollArea = new QScrollArea(page3);
    scrollArea->setWidgetResizable(true);       // 自适应宽度
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff); // 禁用横向滚动

    // ======================
    // 滚动内容容器
    // ======================
    QWidget *container = new QWidget();
    QVBoxLayout *listLayout = new QVBoxLayout(container);
    listLayout->setSpacing(12);        // 每行之间的间距
    listLayout->setContentsMargins(15,15,15,15); // 边距


    listLayout->addWidget(createRoleRow(
        ":/Exiatx.jpg",   // 头像路径
        "能天使高达",
        "hp4000|speed600|attack7000|每次攻击增加自身（1200+160*气势）点攻击。"
        ));

    listLayout->addWidget(createRoleRow(
        ":/Freedomtx.jpg",
        "自由高达",
        "hp3900|speed600|attack6000|进场额外出手一次。"
        ));
    listLayout->addWidget(createRoleRow(
        ":/Justicetx.jpg",
        "正义高达",
        "hp7000|speed400|attack4500|永久免控；气势达到100释放大招，令己阵血量最低的一名友军获得两次免疫。"
        ));
    listLayout->addWidget(createRoleRow(
        ":/Yuanzutx.jpg",
        "元祖高达",
        "hp8000|speed350|attack3000|气势达到100释放大招，大招令元祖获得2次免疫。"
        ));

    listLayout->addWidget(createRoleRow(
        ":/Niutx.jpg",
        "牛高达",
        "hp12000|speed300|attack2800|气势达到100释放大招，增加自身3次嘲讽。"
        ));

    listLayout->addWidget(createRoleRow(
        ":/StrikeFreedomtx.jpg",
        "强袭自由高达",
        "hp6000|speed590|attack8000|气势达到150释放大招，攻击全阵。"
        ));
    listLayout->addWidget(createRoleRow(
        ":/00Qtx.jpg",
        "00Q高达",
        "hp8000|speed400|attack3500|气势达到100释放大招，控制对手两次出手。"
        ));
    listLayout->addWidget(createRoleRow(
        ":/00Rtx.jpg",
        "00R高达",
        "hp7000|speed550|attack5500|每次出手两次。"
        ));

    listLayout->addWidget(createRoleRow(
        ":/Wingtx.jpg",
        "飞翼高达",
        "hp4000|speed550|attack5500|普攻和大招都会狙击敌阵血量最少的精灵；气势达到100释放大招，随目标残血程度增加自身攻击力。"
        ));
    listLayout->addWidget(createRoleRow(
        ":/Ztx.jpg",
        "Zeta高达",
        "hp7000|speed400|attack5000|每次被攻击，增加自身1600点防御；每次攻击，增加自身（1000+12*气势）点防御。"
        ));
    listLayout->addWidget(createRoleRow(
        ":/Otx.jpg",
        "O高达",
        "hp6000|speed300|attack3000|气势达到100释放大招，令友军全阵血量增加3500点（可以复活友军）。"
        ));
    listLayout->addWidget(createRoleRow(
        ":/Shenyitx.jpg",
        "神意高达",
        "hp12000|speed380|attack6000|气势达到100释放大招，攻击一横排，且不使对手增加气势。"
        ));
    listLayout->addWidget(createRoleRow(
        ":/Unicorntx.jpg",
        "独角兽高达",
        "hp10000|speed350|attack3000|气势达到100释放大招，如果身后有友军，增加友军100点气势，2000点攻击；如果独角兽阵亡，也会产生该效果。"
        ));
    listLayout->addWidget(createRoleRow(
        ":/Epeontx.jpg",
        "艾比安高达",
        "hp5000|speed400|attack3500|开局对向施加控制；如果攻击到被控制的目标，伤害*1.8倍。"
        ));
    listLayout->addWidget(createRoleRow(
        ":/Astreatx.jpg",
        "红色正义女神高达",
        "hp8000|speed450|attack3500|每次受到攻击会还击，即便被击败也会临死还击一次。"
        ));

    listLayout->addWidget(createRoleRow(
        ":/HiNiutx.jpg",
        "海牛高达",
        "hp13000|speed380|attack4000|拥有1700点伤害格挡，若受到伤害小于1700，伤害归零。"
        ));
    listLayout->addWidget(createRoleRow(
        ":/Hydtx.jpg",
        "红异端高达",
        "hp5000|speed480|attack3800|对残血目标有斩杀效果，斩杀线取决于目标的防御。"
        ));
    listLayout->addWidget(createRoleRow(
        ":/Sazabitx.jpg",
        "沙扎比",
        "hp9000|speed380|attack4200|进场获得两次免疫。"
        ));
    listLayout->addWidget(createRoleRow(
        ":/Striketx.jpg",
        "强袭高达",
        "hp5000|speed480|attack3800|每次攻击根据目标的攻防特性针对性增加自身属性。（以目标attack=defend+0.2hp为界）\n对手是攻击型，自身防御加2000，对手是防御型，自身攻击加2000"
        ));
    listLayout->addWidget(createRoleRow(
        ":/XinAnzhoutx.jpg",
        "新安洲",
        "hp5000|speed580|attack2800|大招根据自身与目标血量关系触发效果。\n若自身血量低于对方，增加自身一次免疫，2000防御。\n反之，伤害翻1.8倍。"
        ));

    listLayout->addWidget(createRoleRow(
        ":/Shadilitx.jpg",
        "刹帝利",
        "hp10000|speed300|attack3800|受到伤害反弹一半，大招吸血一半。"
        ));


    // 可以无限加……

    // ======================
    // 把容器放进滚动区
    // ======================
    scrollArea->setWidget(container);
    mainLayout->addWidget(scrollArea);
GoBack->raise();
    GoFight->raise();
    stackedWidget->addWidget(page3);



}

QFrame* MainWindow::createRoleRow(const QString& iconPath, const QString& name, const QString& skillInfo)
{
    // 一行的背景卡片（带样式）
    QFrame *rowFrame = new QFrame();
    rowFrame->setStyleSheet(R"(
        QFrame {
            background-color: #ffffff;
            border-radius: 10px;
            border: 1px solid #e0e0e0;
        }
    )");

    // 横向布局：头像 ｜ 文字
    QHBoxLayout *rowLayout = new QHBoxLayout(rowFrame);
    rowLayout->setContentsMargins(12,10,12,10);
    rowLayout->setSpacing(14);

    // ----------------------
    // 左边：头像
    // ----------------------
    QLabel *iconLabel = new QLabel();
    QPixmap pix(iconPath);
    if (!pix.isNull()) {
        // 固定头像大小 80x80，不变形
        pix = pix.scaled(80,80, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        iconLabel->setPixmap(pix);
    }
    iconLabel->setFixedSize(80,80); // 强制头像大小
    iconLabel->setStyleSheet("border-radius: 8px;"); // 圆角头像

    // ----------------------
    // 右边：文字区域（垂直）
    // ----------------------
    QWidget *textWidget = new QWidget();
    QVBoxLayout *textLayout = new QVBoxLayout(textWidget);
    textLayout->setSpacing(6);
    textLayout->setContentsMargins(0,0,0,0);

    // 角色名
    QLabel *nameLabel = new QLabel(name);
    nameLabel->setStyleSheet("font-size:16px; font-weight:bold; color:#222;");

    // 技能介绍
    QLabel *skillLabel = new QLabel(skillInfo);
    skillLabel->setStyleSheet("font-size:14px; color:#555;");
    skillLabel->setWordWrap(true); // 自动换行

    textLayout->addWidget(nameLabel);
    textLayout->addWidget(skillLabel);

    // ----------------------
    // 组装到一行
    // ----------------------
    rowLayout->addWidget(iconLabel);
    rowLayout->addWidget(textWidget, 1); // 1 = 文字占满剩余宽度

    return rowFrame;
}



void MainWindow::goToPage2()
{

    //newImg->setVisible(false);
    stackedWidget->setCurrentIndex(1);
     QMessageBox::information(this, "提示", "欢迎来到高达传说，这是一个九宫格对阵游戏。\n你可以在你左侧的阵上放置最多五位角色。\n将根据各方速度之和决定先手，双方交替出手，直至决出胜负！\n不要忘记运用各个角色的技能特性！\n胜利后，将根据阵上存活人数获得积分奖励（1200+420*存活人数）");
}

void MainWindow::goToPage1()
{
    //newImg->setVisible(true);
    stackedWidget->setCurrentIndex(0);
}

void MainWindow::goToPage3(){

    stackedWidget->setCurrentIndex(2);
}

void MainWindow::goToGamePage(){
    gamePage=new GamePage;
    gamePage->Preset();
    gameWindow = new GameWindow;
    connect(gamePage, &GamePage::attackSignal,
    gameWindow, &GameWindow::onAttackTriggered);
    connect(gamePage,&GamePage::sentResult,gameWindow,&GameWindow::collectResult);
    connect(gamePage,&GamePage::sentResult,this,&MainWindow::ResetEnemy);
connect(gamePage, &GamePage::sendInitHp,gameWindow, &GameWindow::initRolehp);
    connect(gamePage,&GamePage::sendSitu,this,&MainWindow::bonus);
    connect(gamePage,&GamePage::sendPower,gameWindow,&GameWindow::onPowerTriggered);

connect(gameWindow,&GameWindow::sendplay,this,[=]() {
        mmusicPlayer->play();
    });

    qDebug()<<"敌人设置成功";

    // 2. 把 MainWindow 的矩阵数据传给 GameWindow
    gameWindow->setBattleMap(Matrix);
    gamePage->setBattleMap(Matrix);
    int incase=0;
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            if(Matrix[i][j]==0){
                incase++;
            }
        }

    }
    if(incase==9){
        gameWindow->showresult(3);
        return;
    }

    qDebug()<<"矩阵传输成功";
    gameWindow->show();
    mmusicPlayer->stop();



    //connect(gamePage, &GamePage::sendUpdateHp,gameWindow, &GameWindow::updateRolehp);
//有必要给可视化角色传入血量数据。
    gamePage->startbattle();
}
    // 3. 显示游戏窗口


void MainWindow::ListItemClicked(QListWidgetItem* item)
{
    selecteditem = item;
}

void MainWindow::GridClicked(){
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    QListWidgetItem *curItem =selecteditem;
//QListWidgetItem *curItem = List->currentItem();//用一个列表元素型指针指向现在被选中的元素
    gridplaced=btn->property("occupied").toBool();
selectedgrid = btn->objectName().toInt();//记录被按的九宫格的序号。
    //如果格子上已经有了，那么就把之前的角色的速度减去，再把格子设为未占有，把角色对应的item设置为未占有。
    if(gridplaced){
        speedleft-=btn->property("herospeed").toInt();
        qDebug()<<"速度减少"<<btn->property("herospeed").toInt();
        speedtellerl->setText("速度："+QString::number(speedleft));
        btn->setProperty("herospeed",0);
        btn->setIcon(QIcon());
        btn->setProperty("occupied",false);
        List->item(btn->property("heroid").toInt())->setData(Qt::UserRole+1,false);
        btn->setProperty("heroid",0);
        count--;

        if(selectedgrid==1){Matrix[0][2]=0;}
        if(selectedgrid==2){Matrix[1][2]=0;}
        if(selectedgrid==3){Matrix[2][2]=0;}
        if(selectedgrid==4){Matrix[0][1]=0;}
        if(selectedgrid==5){Matrix[1][1]=0;}
        if(selectedgrid==6){Matrix[2][1]=0;}
        if(selectedgrid==7){Matrix[0][0]=0;}
        if(selectedgrid==8){Matrix[1][0]=0;}
        if(selectedgrid==9){Matrix[2][0]=0;}
    }
 if(curItem==nullptr){
        qDebug()<<"没有选择";
     return;}
 itemplaced=curItem->data(Qt::UserRole+1).toBool();//将头文件中声明的变量赋值为该元素的第二个数据
 //用一个按钮型指针指向现在的事件触发者，也就是九宫格的格子
 selecteditemid=curItem->data(Qt::UserRole).toInt();//赋值头文件中的变量，表示item的图鉴序号



//下面，条件判断语句，需要item是否被放，被放置的个数，
    if (!btn) return;//如果没有选中九宫格，就退出操作。
    if (curItem&&itemplaced==false&&count<5){//如果选中了item，且item没有被放置过，且数量小于5.
        chosenspeed=curItem->data(Qt::UserRole+2).toInt();
        btn->setProperty("herospeed",chosenspeed);
        speedleft+=chosenspeed;
        speedtellerl->setText("速度："+QString::number(speedleft));
        qDebug() << "【放置成功】：" << selecteditemid << " → 格子：" << selectedgrid;//播报成功
        if(selectedgrid==1&&itemplaced==0){Matrix[0][2]=selecteditemid;}
        if(selectedgrid==2&&itemplaced==0){Matrix[1][2]=selecteditemid;}
        if(selectedgrid==3&&itemplaced==0){Matrix[2][2]=selecteditemid;}
        if(selectedgrid==4&&itemplaced==0){Matrix[0][1]=selecteditemid;}
        if(selectedgrid==5&&itemplaced==0){Matrix[1][1]=selecteditemid;}
        if(selectedgrid==6&&itemplaced==0){Matrix[2][1]=selecteditemid;}
        if(selectedgrid==7&&itemplaced==0){Matrix[0][0]=selecteditemid;}
        if(selectedgrid==8&&itemplaced==0){Matrix[1][0]=selecteditemid;}
        if(selectedgrid==9&&itemplaced==0){Matrix[2][0]=selecteditemid;}//表示对应的格子放置后，会记录数据到逻辑矩阵上。

        btn->setProperty("occupied",true);count++;
        curItem->setData(Qt::UserRole + 1, true);//将元素的属性改为已经放置
        btn->setProperty("heroid",curItem->data(Qt::UserRole).toInt()-1);
        if(selecteditemid==1){btn->setIcon(QIcon(":/Exiatx.jpg"));btn->setIconSize(QSize(64,64));}
        if(selecteditemid==2){btn->setIcon(QIcon(":/Freedomtx.jpg"));btn->setIconSize(QSize(64,64));}
if(selecteditemid==4){btn->setIcon(QIcon(":/Niutx.jpg"));btn->setIconSize(QSize(64,64));}
if(selecteditemid==3){btn->setIcon(QIcon(":/Yuanzutx.jpg"));btn->setIconSize(QSize(64,64));}
if(selecteditemid==5){btn->setIcon(QIcon(":/StrikeFreedomtx.jpg"));btn->setIconSize(QSize(64,64));}
if(selecteditemid==6){btn->setIcon(QIcon(":/00Qtx.jpg"));btn->setIconSize(QSize(64,64));}
if(selecteditemid==7){btn->setIcon(QIcon(":/Unicorntx.jpg"));btn->setIconSize(QSize(64,64));}
if(selecteditemid==9){btn->setIcon(QIcon(":/00Rtx.jpg"));btn->setIconSize(QSize(64,64));}
if(selecteditemid==8){btn->setIcon(QIcon(":/Levitx.jpg"));btn->setIconSize(QSize(64,64));}
if(selecteditemid==11){btn->setIcon(QIcon(":/Justicetx.jpg"));btn->setIconSize(QSize(64,64));}
if(selecteditemid==10){btn->setIcon(QIcon(":/Wingtx.jpg"));btn->setIconSize(QSize(64,64));}
if(selecteditemid==12){btn->setIcon(QIcon(":/Ztx.jpg"));btn->setIconSize(QSize(64,64));}//表示根据选择的角色给格子可视化。
btn->setToolTip(r->group[selecteditemid].name+"\n"+r->group[selecteditemid].inform);
btn->setToolTipDuration(0);
selecteditem=nullptr;

//把这里写完，然后写一个信号槽函数，构建通向gamepage的按钮，然后就是写游戏内容了，在另一个源文件。还需要显示一下敌阵。




    }




}


void MainWindow::Reset(){

    QList<QPushButton*> btnList;
    for (int i = 1; i <= 9; i++) {
        QPushButton *btn = findChild<QPushButton*>(QString::number(i)); // 按objectName找按钮
        if (btn) {
            btnList.append(btn);
            // 清空图标（关键：让按钮回归空白）
            btn->setIcon(QIcon()); // 设为空图标
            //btn->setIconSize(QSize(0, 0)); // 可选：重置图标大小
            // 重置按钮的occupied属性为false
            btn->setProperty("occupied", false);
        }
    }

    for (int i = 0; i < List->count(); i++) { // List是你的QListWidget对象
        QListWidgetItem *item = List->item(i);
        if (item) {
            item->setData(Qt::UserRole + 1, false); // 改回未放置
        }
    }

    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            Matrix[row][col] = 0;
    }
    }
    count = 0; // 计数归零
    speedleft=0;
    speedtellerl->setText("速度：0");


}


void MainWindow::ResetEnemy(int result){
    if(result==1){story++;
        QList<QPushButton*> btnList2;
        for (int i = 1; i <= 9; i++) {
            QPushButton *btn = findChild<QPushButton*>(QString::number(i+10)); // 按objectName找按钮
            if (btn) {
                //btnList2.append(btn);
                btn->setIcon(QIcon()); // 设为空图标
                btn->setProperty("occupied", false);//btn具有occupied，speed，objectname，heroid,也可以直接根据btnlist2数组遍历这里的按钮。
                btn->setProperty("speed",0);
                btn->setProperty("heroid",0);
                btn->setToolTip("");

            }
        }

    }

    //还需要清空所有可视化item


    if(story==0){
        speedtellerr->setText("速度：2400");
        btnList2[4]->setIcon(QIcon(":/IStx.jpg"));btnList2[4]->setIconSize(QSize(64,64));Matrix[1][4]=13;
        btnList2[4]->setToolTip(gamePage->group[13].name+"\n"+gamePage->group[13].inform);
        btnList2[4]->setToolTipDuration(0);
    }
//设置的内容包括btnlist2的icon，以及矩阵的标号。
    if(story==1){

        //先清空之前的对象。
        Matrix[1][4]=0;
speedtellerr->setText("速度：2130");
        btnList2[1]->setIcon(QIcon(":/Epeontx.jpg"));btnList2[1]->setIconSize(QSize(64,64));Matrix[1][3]=14;
        btnList2[1]->setToolTip(gamePage->group[14].name+"\n"+gamePage->group[14].inform);
        btnList2[1]->setToolTipDuration(0);
        btnList2[3]->setIcon(QIcon(":/Astreatx.jpg"));btnList2[3]->setIconSize(QSize(64,64));Matrix[0][4]=15;
        btnList2[3]->setToolTip(gamePage->group[15].name+"\n"+gamePage->group[15].inform);
        btnList2[3]->setToolTipDuration(0);
        btnList2[5]->setIcon(QIcon(":/Xunleitx.jpg"));btnList2[5]->setIconSize(QSize(64,64));Matrix[2][4]=17;
        btnList2[5]->setToolTip(gamePage->group[17].name+"\n"+gamePage->group[17].inform);
        btnList2[5]->setToolTipDuration(0);
        btnList2[6]->setIcon(QIcon(":/Shenyitx.jpg"));btnList2[6]->setIconSize(QSize(64,64));Matrix[0][5]=18;
        btnList2[6]->setToolTip(gamePage->group[18].name+"\n"+gamePage->group[18].inform);
        btnList2[6]->setToolTipDuration(0);
        btnList2[8]->setIcon(QIcon(":/Otx.jpg"));btnList2[8]->setIconSize(QSize(64,64));Matrix[2][5]=16;
        btnList2[8]->setToolTip(gamePage->group[16].name+"\n"+gamePage->group[16].inform);
        btnList2[8]->setToolTipDuration(0);
        informer->setText("第二关:5v5，详见角色介绍，注意右下角O高达开大会复活全阵。");
    }

    if(story==2){
        speedtellerr->setText("速度：1920");
        Matrix[1][3]=0;Matrix[0][4]=0;Matrix[2][4]=0;Matrix[0][5]=0;Matrix[2][5]=0;
        btnList2[0]->setIcon(QIcon(":/HiNiutx.jpg"));btnList2[0]->setIconSize(QSize(64,64));Matrix[0][3]=19;
        btnList2[0]->setToolTip(gamePage->group[19].name+"\n"+gamePage->group[19].inform);
        btnList2[0]->setToolTipDuration(0);

        btnList2[2]->setIcon(QIcon(":/Sazabitx.jpg"));btnList2[2]->setIconSize(QSize(64,64));Matrix[2][3]=20;
        btnList2[2]->setToolTip(gamePage->group[20].name+"\n"+gamePage->group[20].inform);
        btnList2[2]->setToolTipDuration(0);

        btnList2[3]->setIcon(QIcon(":/Hydtx.jpg"));btnList2[3]->setIconSize(QSize(64,64));Matrix[0][4]=23;
        btnList2[3]->setToolTip(gamePage->group[23].name+"\n"+gamePage->group[23].inform);
        btnList2[3]->setToolTipDuration(0);

        btnList2[5]->setIcon(QIcon(":/Otx.jpg"));btnList2[5]->setIconSize(QSize(64,64));Matrix[2][4]=16;
        btnList2[5]->setToolTip(gamePage->group[16].name+"\n"+gamePage->group[16].inform);
        btnList2[5]->setToolTipDuration(0);

        btnList2[7]->setIcon(QIcon(":/Shenyitx.jpg"));btnList2[7]->setIconSize(QSize(64,64));Matrix[1][5]=18;
        btnList2[7]->setToolTip(gamePage->group[18].name+"\n"+gamePage->group[18].inform);
        btnList2[7]->setToolTipDuration(0);


informer->setText("第三关:5v5,详见角色介绍。");

    }
    if(story>=3){informer->setText("恭喜全部过关！接下来为无限随机关卡");}

    if(story>=3&&result==1){
        autoSetEnemy();
    }

}

void MainWindow::autoSetEnemy(){
    for (int i = 0; i < 3; i++) {
        for (int j = 3; j < 6; j++) {
            Matrix[i][j] = 0;//清空逻辑矩阵
        }
    }
 Runner->update();
    for (int i = 0; i < 9; i++) {
        QPushButton *btn = findChild<QPushButton*>(QString::number(i+11));
        if (btn) {
            btn->setIcon(QIcon()); // 设为空图标
            btn->setProperty("occupied", false);//btn具有occupied，speed，objectname，heroid,也可以直接根据btnlist2数组遍历这里的按钮。
            btn->setProperty("speed",0);
            btn->setProperty("heroid",0);
            btn->setToolTip("");
        }}
        speedright=0;
        int indexx=0;
        for(int i=0;i<3;i++){

            for(int j=0;j<3;j++){
                int id=Runner->getUniqueRand();
                QString path=respreload::roleImageMap[id];
                if(id==13){r->group[13].speed=400;}
                btnList2[indexx]->setProperty("speed",r->group[id].speed);
                speedright+=r->group[id].speed;
                btnList2[indexx]->setProperty("heroid",id);
                btnList2[indexx]->setProperty("occupied", true);
                btnList2[indexx]->setIcon(QIcon(path));
                btnList2[indexx]->setFixedSize(QSize(64,64));
                btnList2[indexx]->setToolTip(gamePage->group[id].name+"\n"+gamePage->group[id].inform);
                btnList2[indexx]->setToolTipDuration(0);
                int xx=gamePage->ro[indexx].x;
                int yy=gamePage->ro[indexx].y;
                Matrix[xx][yy]=id;
                indexx++;
            }
        }


 speedtellerr->setText("速度："+QString::number(speedright));


}



void MainWindow::bonus(int Matrix[3][6]){
    int x=0;
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            if(Matrix[i][j]!=0&&gamePage->group[Matrix[i][j]].hp>0){
                x++;
            }
        }

    }

    score+=420*x;
    scoreteller->setText("score:"+QString::number(score));

}




MainWindow::~MainWindow()
{
    delete ui;
}
