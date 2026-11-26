#include "gamewindow.h"
#include <QVBoxLayout>
#include <QColor>
#include<roleitem.h>
#include<QQueue>
#include <QGraphicsTextItem>
#include <QPropertyAnimation>
#include <QFont>
#include<respreload.h>
#include<gamepage.h>
#include<QParallelAnimationGroup>
#include<QMessageBox>
#include<QList>
#include <QMediaPlayer>
#include <QAudioOutput>
#include<QCloseEvent>

GameWindow::GameWindow(QWidget *parent)
    : QWidget(parent)
{
    setWindowFlags(Qt::FramelessWindowHint);
    // 窗口大小
    this->setFixedSize(1200, 675);
    this->setWindowTitle("高达传说");

    musicPlayer = new QMediaPlayer(this);
    audioOut = new QAudioOutput(this);

    // 绑定播放器和音频输出
    musicPlayer->setAudioOutput(audioOut);


    musicPlayer->setSource(QUrl("qrc:/Sample1/Music/UVERworldSong.mp3"));

    // 设置音量 0~1
    audioOut->setVolume(0.4);

    // 开始播放
    musicPlayer->play();


    // 场景 + 视图
    scene = new QGraphicsScene(this);
    scene->setSceneRect(0, 0, 1200, 635);
    view = new QGraphicsView(this);

    view->setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
    view->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    // 关闭所有自动变换
    view->setTransform(QTransform());
    // 强制关闭滚动条，防止自动滚动
    view->setDragMode(QGraphicsView::NoDrag);
    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    // 防止视口更新导致的偏移
    view->setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
    // 关键：让 view 控件本身铺满整个窗口，没有任何留白
    view->setGeometry(0, 0, 1200, 675);
view->setScene(scene);

    QPixmap bg(":/background2.jpg");
    if (!bg.isNull()) {
        QPixmap scaledBg = bg.scaled(1200, 675,
                                     Qt::KeepAspectRatioByExpanding,
                                     Qt::SmoothTransformation);
        QGraphicsPixmapItem* bgItem = scene->addPixmap(scaledBg);
        // 背景贴死场景左上角，不偏移
        bgItem->setPos(0, -10);
        // 背景放到最底层，不挡角色
        bgItem->setZValue(-100);
        // 关键：把背景放到最底层
    } else {
        qDebug() << "背景图加载失败";
        view->setBackgroundBrush(Qt::darkGray);
    }



    // 布局
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(view);
    this->setLayout(layout);
    qDebug()<<"layout创建成功";

    //gamePage = new GamePage(this);
    qDebug()<<"gamepage创建成功";

    //GameWindow* gameWindow = new GameWindow;

    // 初始化坐标 + 战场
    initCoordinate();



    connect(this,&GameWindow::closeEvent,this,&GameWindow::clearVision);
    //只要监听到游戏窗口被关闭，就清空一下动画界面的所有视觉
}

// 初始化双九宫格坐标
void GameWindow::initCoordinate()
{
    gridLeft[0][0] = QPointF(180, 180);
    gridLeft[0][1] = QPointF(320, 180);
    gridLeft[0][2] = QPointF(460, 180);

    gridLeft[1][0] = QPointF(180, 320);
    gridLeft[1][1] = QPointF(320, 320);
    gridLeft[1][2] = QPointF(460, 320);

    gridLeft[2][0] = QPointF(180, 460);
    gridLeft[2][1] = QPointF(320, 460);
    gridLeft[2][2] = QPointF(460, 460);

    gridRight[0][0] = QPointF(740, 180);//右阵第一列第一行
    gridRight[0][1] = QPointF(880, 180);//右阵第二列第一行
    gridRight[0][2] = QPointF(1020, 180);//右阵第三列第一行
//行数，列数，1表示靠前，2表示靠后
    gridRight[1][0] = QPointF(740, 320);
    gridRight[1][1] = QPointF(880, 320);
    gridRight[1][2] = QPointF(1020, 320);

    gridRight[2][0] = QPointF(740, 460);
    gridRight[2][1] = QPointF(880, 460);
    gridRight[2][2] = QPointF(1020, 460);
//阵型和视觉的位置有误。


}

void GameWindow::setBattleMap(int map[3][6]){
    for(int i=0;i<3;i++){
        for(int j=0;j<6;j++)
        {battleMap[i][j]=map[i][j];}
    }
    qDebug()<<"复制阵容成功";

    //先清空一下阵容
    for(int row=0; row<3; row++){
        for(int col=0; col<6; col++){
            createRoleItem(0, row, col);//创建角色的属性包括，序号，行，列
        }
    }

    for(int row=0; row<3; row++){
        for(int col=0; col<6; col++){
            int roleId = battleMap[row][col];
            if(roleId == 0) continue;
            createRoleItem(roleId, row, col);//创建角色的属性包括，序号，行，列
        }
    }
    qDebug()<<"创建角色成功";
//在Matrix中，敌阵的第一列的y坐标为3，第二列为4，第三列为5.
}


// 创建角色（修复版：RoleItem）
void GameWindow::createRoleItem(int roleId, int row, int col)
{

    RoleItem* item = new RoleItem;
    item->roleId = roleId;


    bool isLeft = (col < 2.5);

    item->x=row;
    item->y=col;

//

    int gridRow = row;
    int gridCol = isLeft?col:col-3;

    QPointF pos = isLeft ? gridLeft[gridRow][gridCol] : gridRight[gridRow][gridCol];
    item->setPos(pos);


    if(roleId!=0){QPixmap pix=respreload::imagCache[roleId-1];
        if(roleId==9||roleId==3||roleId==19||roleId==7||roleId==2||roleId==18){
            pix = pix.transformed(QTransform().scale(-1, 1));
        }

        if(col>=3){pix = pix.transformed(QTransform().scale(-1, 1));}
        item->setPixmap(pix);
        scene->addItem(item);
        roleItems[roleId] = item;
        qDebug() << "存入 roleId:" << roleId
                 << "当前QMap大小:" << roleItems.size()
                 << "QMap地址:" << &roleItems;

    }


}

// ======================
// 核心：修复后的攻击动画
// 无报错！平滑移动！
// ======================
void GameWindow::playAttackAnimation(int attackerId, int targetId,int damage,int targethp,int form)
{

   if(form==0){
    isPlayingAnimation=true;
    // 获取攻击者和目标
    attacker = roleItems.value(attackerId);//根据id可以搜索到具体的item。那应该也可以根据pos找到相邻的item

    qDebug()<< "当前QMap大小:" << roleItems.size()
             << "QMap地址:" << &roleItems;
    if(attacker->itemhp<=0){attacker->setVisible(true);}

    target = roleItems.value(targetId);

    //在可视化存储现有的hp


    if(!attacker || !target) return;//在群攻的条件下，如何找到与目标相邻的item？

    QPointF startPos = attacker->pos();
    QPointF endPos = target->pos();

    // 1. 前冲动画
    QPropertyAnimation* anim1 = new QPropertyAnimation(attacker, "pos");
    anim1->setDuration(400);
    anim1->setStartValue(startPos);
    anim1->setEndValue(startPos + (endPos - startPos) * 0.7);

    // 2. 回弹动画
    QPropertyAnimation* anim2 = new QPropertyAnimation(attacker, "pos");
    anim2->setDuration(600);
    anim2->setEndValue(startPos);


    // 组合动画
    QSequentialAnimationGroup* groupp = new QSequentialAnimationGroup;

    groupp->addAnimation(anim1);
    groupp->addAnimation(anim2);

    connect(groupp, &QSequentialAnimationGroup::finished,
            this, [this,damage,targetId]()
            { // 关键：播完这一下，才允许下一次出手
        showFloatingText(
            target->pos() + QPointF(20, -30),
            QString::number(damage),
            QColor(255, 30, 30),
            22
            );
        target->setHp(target->itemhp-damage);
if(target->itemhp<=0){
            target->setHp(0);
    target->setVisible(false);}
if(targetId==25){attacker->setHp(attacker->itemhp-(damage/2));
    showFloatingText(
        attacker->pos() + QPointF(20, -30),
        "反伤"+QString::number(damage/2),
        QColor(255, 30, 30),
        22
        );
}

update();
if(attacker->itemhp<=0){attacker->setVisible(false);}
        isPlayingAnimation=false;
                playNextAttack();


            });


    groupp->start(QAbstractAnimation::DeleteWhenStopped);



   }//form的if语句

   if(form==25){
       playAttackAnimation(attackerId,targetId,damage,targethp,0);
       showFloatingText(
           attacker->pos() + QPointF(20, -30),
           "吸血"+QString::number(damage),
           QColor(0, 255, 0),
           22
           );
       attacker->setHp(attacker->itemhp+(damage/2));
   }

   //群攻，或者群体治疗，再写两个if语句
   if(form==5){//强袭自由的群攻实现
       isPlayingAnimation=true;
       // 获取攻击者和目标
       attacker = roleItems.value(attackerId);//根据id可以搜索到具体的item。那应该也可以根据pos找到相邻的item

       target = roleItems.value(targetId);

       if(!attacker || !target) return;//在群攻的条件下，如何找到与目标相邻的item？

       QPixmap bg(":/SFfield.png");
       if (!bg.isNull()) {
           QPixmap scaledBg = bg.scaled(1200, 675,
                                        Qt::KeepAspectRatioByExpanding,
                                        Qt::SmoothTransformation);
           QGraphicsPixmapItem* bgItem = scene->addPixmap(scaledBg);
           // 背景贴死场景左上角，不偏移
           bgItem->setPos(-20, 0);
           // 背景放到最底层，不挡角色
           bgItem->setZValue(-100);
           // 关键：把背景放到最底层
       } else {
           qDebug() << "背景图加载失败";
           view->setBackgroundBrush(Qt::darkGray);
       }

       QPointF startPos = attacker->pos();
       QPointF endPos = startPos+QPointF(0,-40);

       // 1. 前冲动画
       QPropertyAnimation* anim1 = new QPropertyAnimation(attacker, "pos");
       anim1->setDuration(400);
       anim1->setStartValue(startPos);
       anim1->setEndValue(endPos);

       // 2. 回弹动画
       QPropertyAnimation* anim2 = new QPropertyAnimation(attacker, "pos");
       anim2->setDuration(600);
       anim2->setEndValue(startPos);

       QGraphicsTextItem* floatTxt = new QGraphicsTextItem();//在这里为了保证动画的顺序，没法直接调用showfloating函数，必须再复写一遍，然后传入原有的动画队列。
       floatTxt->setPlainText("强袭自由攻击全阵");
       floatTxt->setPos(startPos);

       // 字体样式
       QFont f;
       f.setBold(true);
       f.setPixelSize(22);
       floatTxt->setFont(f);
       floatTxt->setDefaultTextColor(QColor(255,215,0));

       // 底层，不挡血条
       floatTxt->setZValue(20);

       // 加入场景
       scene->addItem(floatTxt);

       // 2. 上浮动画 Y 向上偏移
       QPropertyAnimation* moveAnim = new QPropertyAnimation(floatTxt, "pos");
       moveAnim->setDuration(300);
       moveAnim->setStartValue(startPos);
       moveAnim->setEndValue(QPointF(startPos.x()+30, startPos.y()));

       // 3. 透明度渐隐
       QPropertyAnimation* opacityAnim = new QPropertyAnimation(floatTxt, "opacity");
       opacityAnim->setDuration(300);
       opacityAnim->setStartValue(1.0);
       opacityAnim->setEndValue(0.0);



       // 组合动画
       QSequentialAnimationGroup* groupp = new QSequentialAnimationGroup;
       groupp->addAnimation(moveAnim);
       groupp->addAnimation(opacityAnim);
       groupp->addAnimation(anim1);
       groupp->addAnimation(anim2);

       // 👇 这一段直接粘贴进你的 playAttackAnimation 函数里即可
       QList<RoleItem*> groupTargets;

       // 遍历所有角色，找到【和目标同X坐标、是敌人】的所有单位
       for (RoleItem* item : roleItems)
       {
           if (!item) continue;
           //强袭自由，攻击全阵，索敌：x坐标异侧即可。
           bool isEnemy=((item->pos().x()-600)*(target->pos().x()-600)>0);//表示选中的遍历item和原先的单个目标是同一个阵营
bool Alive=(item->itemhp>0);

           // 3. 符合条件就加入群攻列表
           if (isEnemy&&Alive)
           {
               groupTargets.append(item);//收集到所有敌人的item,动画放完时，再结算血量
           }
       }


       connect(groupp, &QSequentialAnimationGroup::finished,
               this, [this,damage,groupTargets]()
               { // 关键：播完这一下，才允许下一次出手
           for(RoleItem* enemy:groupTargets){
                   showFloatingText(
                       enemy->pos() + QPointF(20, -30),
                       QString::number(damage),
                       QColor(255, 30, 30),
                   22);
               enemy->setHp(enemy->itemhp-damage);
                   update();
                   if(enemy->itemhp<=0){
                   enemy->setHp(0);
                       update();
                       enemy->setVisible(false);}
                   }

                   isPlayingAnimation=false;
                   playNextAttack();
               });

       groupp->start(QAbstractAnimation::DeleteWhenStopped);

       //如何判断群攻对象的hp用以及时让其消失？

   }//强袭自由的攻击动画实现

   if(form==18){
       isPlayingAnimation=true;
       // 获取攻击者和目标
       attacker = roleItems.value(attackerId);//根据id可以搜索到具体的item。那应该也可以根据pos找到相邻的item

       target = roleItems.value(targetId);

       if(!attacker || !target) return;//在群攻的条件下，如何找到与目标相邻的item？

       QPointF startPos = attacker->pos();
       QPointF endPos = startPos+QPointF(0,-40);

       // 1. 前冲动画
       QPropertyAnimation* anim1 = new QPropertyAnimation(attacker, "pos");
       anim1->setDuration(200);
       anim1->setStartValue(startPos);
       anim1->setEndValue(endPos);

       // 2. 回弹动画
       QPropertyAnimation* anim2 = new QPropertyAnimation(attacker, "pos");
       anim2->setDuration(300);
       anim2->setEndValue(startPos);

       QGraphicsTextItem* floatTxt = new QGraphicsTextItem();//在这里为了保证动画的顺序，没法直接调用showfloating函数，必须再复写一遍，然后传入原有的动画队列。
       floatTxt->setPlainText("攻击一横排");
       floatTxt->setPos(startPos);

       // 字体样式
       QFont f;
       f.setBold(true);
       f.setPixelSize(22);
       floatTxt->setFont(f);
       floatTxt->setDefaultTextColor(QColor(50,50,50));

       // 底层，不挡血条
       floatTxt->setZValue(20);

       // 加入场景
       scene->addItem(floatTxt);

       // 2. 上浮动画 Y 向上偏移 -80
       QPropertyAnimation* moveAnim = new QPropertyAnimation(floatTxt, "pos");
       moveAnim->setDuration(300);
       moveAnim->setStartValue(startPos);
       moveAnim->setEndValue(QPointF(startPos.x()+30, startPos.y()));

       // 3. 透明度渐隐
       QPropertyAnimation* opacityAnim = new QPropertyAnimation(floatTxt, "opacity");
       opacityAnim->setDuration(300);
       opacityAnim->setStartValue(1.0);
       opacityAnim->setEndValue(0.0);




       // 组合动画
       QSequentialAnimationGroup* groupp = new QSequentialAnimationGroup;
       groupp->addAnimation(moveAnim);
       groupp->addAnimation(opacityAnim);
       groupp->addAnimation(anim1);
       groupp->addAnimation(anim2);



       // 👇 这一段直接粘贴进你的 playAttackAnimation 函数里即可
       QList<RoleItem*> groupTargets;

       // 遍历所有角色，找到【和目标同X坐标、是敌人】的所有单位
       for (RoleItem* item : roleItems)
       {
           if (!item) continue;
           //神意，攻击一列,寻找与单个目标同列且同阵营的所有目标
           bool isEnemy=((item->pos().x()-600)*(target->pos().x()-600)>0);
           bool sameRow=(item->pos().y()==target->pos().y());
           bool Alive=(item->itemhp>0);
           // 3. 符合条件就加入群攻列表
           if (isEnemy&&sameRow&&Alive)
           {
               groupTargets.append(item);//收集到所有敌人的item
               //实现伤害的视觉
           }
       }


       connect(groupp, &QSequentialAnimationGroup::finished,
               this, [this,damage,groupTargets]()
               { // 关键：播完这一下，才允许下一次出手
                   for(RoleItem* enemy:groupTargets){
                       showFloatingText(
                           enemy->pos() + QPointF(20, -30),
                           QString::number(damage),
                           QColor(255, 30, 30),
                           22
                           );
                       enemy->setHp(enemy->itemhp-damage);
                       update();
                       if(enemy->itemhp<=0){
                           enemy->setHp(0);
                           update();
                           enemy->setVisible(false);}//实现对视觉存在的控制
qDebug()<<"视觉角色和对应数据血量"<<enemy->roleId<<" "<<enemy->itemhp;
                   }

                   isPlayingAnimation=false;
                   playNextAttack();
               });

       groupp->start(QAbstractAnimation::DeleteWhenStopped);


   }//神意的攻击动画实现

   if(form==16){//O高达的治疗友军动画实现

       isPlayingAnimation=true;
       // 获取攻击者和目标
       attacker = roleItems.value(attackerId);//根据id可以搜索到具体的item。那应该也可以根据pos找到相邻的item

       target = roleItems.value(targetId);

       if(!attacker || !target) return;//在群攻的条件下，如何找到与目标相邻的item？

       QPointF startPos = attacker->pos();
       QPointF endPos = startPos+QPointF(0,-40);

       QGraphicsTextItem* floatTxt = new QGraphicsTextItem();//在这里为了保证动画的顺序，没法直接调用showfloating函数，必须再复写一遍，然后传入原有的动画队列。
       floatTxt->setPlainText("O高达治疗全阵");
       floatTxt->setPos(startPos);

       // 字体样式
       QFont f;
       f.setBold(true);
       f.setPixelSize(22);
       floatTxt->setFont(f);
       floatTxt->setDefaultTextColor(QColor(0,255,0));

       // 底层，不挡血条
       floatTxt->setZValue(20);

       // 加入场景
       scene->addItem(floatTxt);

       // 2. 上浮动画 Y 向上偏移 -80
       QPropertyAnimation* moveAnim = new QPropertyAnimation(floatTxt, "pos");
       moveAnim->setDuration(300);
       moveAnim->setStartValue(startPos);
       moveAnim->setEndValue(QPointF(startPos.x()+30, startPos.y()));

       // 3. 透明度渐隐
       QPropertyAnimation* opacityAnim = new QPropertyAnimation(floatTxt, "opacity");
       opacityAnim->setDuration(300);
       opacityAnim->setStartValue(1.0);
       opacityAnim->setEndValue(0.0);








       // 1. 前冲动画
       QPropertyAnimation* anim1 = new QPropertyAnimation(attacker, "pos");
       anim1->setDuration(400);
       anim1->setStartValue(startPos);
       anim1->setEndValue(endPos);

       // 2. 回弹动画
       QPropertyAnimation* anim2 = new QPropertyAnimation(attacker, "pos");
       anim2->setDuration(600);
       anim2->setEndValue(startPos);


       // 组合动画
       QSequentialAnimationGroup* groupp = new QSequentialAnimationGroup;

       groupp->addAnimation(moveAnim);
       groupp->addAnimation(opacityAnim);
       groupp->addAnimation(anim1);
       groupp->addAnimation(anim2);


       QList<RoleItem*> groupTargets;

       // 遍历所有角色，找到【和目标同X坐标、是敌人】的所有单位
       for (RoleItem* item : roleItems)
       {
           if (!item) continue;
           //O高达，找到所有友军
           bool isFriend=((item->pos().x()-600)*(attacker->pos().x()-600)>0);//attacker即0高达的位置，x坐标和他在同一侧就行了。


           if (isFriend)
           {
               groupTargets.append(item);//收集到所有敌人的item
           }
       }


       connect(groupp, &QSequentialAnimationGroup::finished,
               this, [this,damage,groupTargets]()
               { // 关键：播完这一下，才允许下一次出手

                   for(RoleItem* enemy:groupTargets){
               enemy->setHp(enemy->itemhp+damage);
                       update();
                       showFloatingText(
                           enemy->pos() + QPointF(20, -30),
                           QString::number(damage),
                           QColor(0, 255, 0),
                           22
                           );
               if(enemy->itemhp>0){enemy->setVisible(true);}
               qDebug()<<"视觉角色和对应数据血量"<<enemy->roleId<<" "<<enemy->itemhp;
                   }


                   isPlayingAnimation=false;
                   playNextAttack();
               });

       groupp->start(QAbstractAnimation::DeleteWhenStopped);
   }


}

void GameWindow::updatePowerV(int Matrix[3][6]){

    for(int i=0;i<3;i++){
        for(int j=0;j<6;j++){
            int x=i;int y=j;
    RoleItem* foundItem = nullptr;

    // 👇 这就是你要的：根据 x 和 y 找 item
    for (RoleItem* item : roleItems) {
        if (item->x ==x && item->y ==y) {
            foundItem = item;
            int varia=Matrix[i][j];
            foundItem->setPower(varia);
            break;
        }
    }


    }
    }

}



void GameWindow::onAttackTriggered(int attackerId, int targetId,int damage,int targethp,int form)
{
    attackQueue.enqueue({attackerId, targetId, damage,targethp,form});

    if (!isPlayingAnimation) {
        playNextAttack();
    }
}

void GameWindow::onPowerTriggered(int Matrix[3][6]){
    PowerData mat;

    // 2. 把传入的 Matrix 内容复制进去
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 6; j++) {
            mat.PowerMatrixVisual[i][j] = Matrix[i][j];
        }
    }

    // 3. 把结构体放进队列
    powerQueue.enqueue(mat);
}


void GameWindow::playNextAttack()
{
    // 如果队列空了 → 结束
    if(attackQueue.isEmpty()){
        isPlayingAnimation = false;
        showresult(Result);
        return;
    }

    // 取出一组攻击
    auto attack = attackQueue.dequeue();
    playAttackAnimation(attack.attackerId, attack.targetId, attack.damage,attack.targethp,attack.form);

    if(attackQueue.isEmpty()){
        return;
    }
    auto power = powerQueue.dequeue();
    //playAttackAnimation(attack.attackerId, attack.targetId, attack.damage,attack.targethp,attack.form);
    updatePowerV(power.PowerMatrixVisual);

    // 播放动画
}

/*void GameWindow::updateNextPower(){


    auto power = powerQueue.dequeue();
    //playAttackAnimation(attack.attackerId, attack.targetId, attack.damage,attack.targethp,attack.form);
    updatePowerV(power.PowerMatrixVisual);

}*/


void GameWindow::initRolehp(int roleId, int hp)
{
    if (!roleItems.contains(roleId)) return;
    setitem = roleItems[roleId];
    setitem->initHp(hp); // 给item设置初始血量
    setitem->setHp(hp);
    qDebug()<<"调用了初始化血条";
}



void GameWindow::showFloatingText(QPointF startPos,
                                  const QString& text,
                                  QColor color,
                                  int fontSize)
{
    // 1. 创建文字item
    QGraphicsTextItem* floatTxt = new QGraphicsTextItem();
    floatTxt->setPlainText(text);
    floatTxt->setPos(startPos);

    // 字体样式
    QFont f;
    f.setBold(true);
    f.setPixelSize(fontSize);
    floatTxt->setFont(f);
    floatTxt->setDefaultTextColor(color);

    // 底层，不挡血条
    floatTxt->setZValue(20);

    // 加入场景
    scene->addItem(floatTxt);

    // 2. 上浮动画 Y 向上偏移 -80
    QPropertyAnimation* moveAnim = new QPropertyAnimation(floatTxt, "pos");
    moveAnim->setDuration(1200);
    moveAnim->setStartValue(startPos);
    moveAnim->setEndValue(QPointF(startPos.x()+30, startPos.y() - 80));

    // 3. 透明度渐隐
    QPropertyAnimation* opacityAnim = new QPropertyAnimation(floatTxt, "opacity");
    opacityAnim->setDuration(1200);
    opacityAnim->setStartValue(1.0);
    opacityAnim->setEndValue(0.0);

    // 4. 动画组并行
    QParallelAnimationGroup* group = new QParallelAnimationGroup();
    group->addAnimation(moveAnim);
    group->addAnimation(opacityAnim);

    // 结束自动销毁，防泄漏
    connect(group, &QParallelAnimationGroup::finished, floatTxt, &QGraphicsTextItem::deleteLater);
    connect(group, &QParallelAnimationGroup::finished, group, &QParallelAnimationGroup::deleteLater);



    group->start();
}

void GameWindow::showresult(int result){
        QMessageBox msgBox;
    msgBox.setWindowTitle("战斗结果");
    if (result==1) {
        msgBox.setText("🎉 恭喜你！战斗胜利！");
        msgBox.setIcon(QMessageBox::Information); // 胜利用信息图标

    }
    if(result==2)
    {
        msgBox.setText("💔 很遗憾，战斗失败了！");
        msgBox.setIcon(QMessageBox::Warning); // 失败用警告图标
    }
    if(result==3)
    {
        msgBox.setText("未布阵，你干嘛？");
        msgBox.setIcon(QMessageBox::Warning); // 失败用警告图标
    }

    // 只显示OK按钮
    msgBox.setStandardButtons(QMessageBox::Ok);
    msgBox.setDefaultButton(QMessageBox::Ok);

    // 2. 显示弹窗，等待用户点击OK
    int ret = msgBox.exec();
    if (ret == QMessageBox::Ok) {

        GameWindow::close();
        emit sendplay();
        //MainWindow->mmusicPlayer->play();

    }

}

void GameWindow::clearVision(){

    for (RoleItem* item : roleItems){

        if (!item) continue;

        item->setVisible(false);

    }


}

void GameWindow::closeEvent(QCloseEvent *event)
{
    musicPlayer->stop();  // 关闭前先停音乐
    event->accept();
}


void GameWindow::collectResult(int result){

    Result=result;
}