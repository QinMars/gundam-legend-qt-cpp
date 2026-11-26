#include "gamepage.h"
#include "ui_gamepage.h"
#include<QString>
#include<mainwindow.h>
#include<gamewindow.h>
#include<roleitem.h>
#include<QThread>
#include<algorithm>
#include<QList>
GamePage::GamePage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::GamePage)
{
    ui->setupUi(this);

    fightTimer = new QTimer(this);
    fightTimer->setInterval(100);

    // 绑定战斗逻辑（每次定时器到点就执行这里）
  connect(fightTimer, &QTimer::timeout, this, &GamePage::battletick);

}



void GamePage::Preset(){
   lo[0].x = 0; lo[0].y = 2;
    lo[1].x = 1; lo[1].y = 2;
    lo[2].x = 2; lo[2].y = 2;
    lo[3].x = 0; lo[3].y = 1;
    lo[4].x = 1; lo[4].y = 1;
    lo[5].x = 2; lo[5].y = 1;
    lo[6].x = 0; lo[6].y = 0;
    lo[7].x = 1; lo[7].y = 0;
    lo[8].x = 2; lo[8].y = 0;

    lo[9].x=0;lo[9].y=2;
//第一行第四列，
    //第二行第四列，第三行第四列
    //第一行第五列。....
    ro[0].x = 0; ro[0].y = 3;
    ro[1].x = 1; ro[1].y = 3;
    ro[2].x = 2; ro[2].y = 3;
    ro[3].x = 0; ro[3].y = 4;
    ro[4].x = 1; ro[4].y = 4;
    ro[5].x = 2; ro[5].y = 4;
    ro[6].x = 0; ro[6].y = 5;
    ro[7].x = 1; ro[7].y = 5;
    ro[8].x = 2; ro[8].y = 5;

    ro[9].x=0;ro[9].y=2;

group[0].hp=0;group[0].speed=0;group[0].name=0;group[0].attack=0;
group[1].hp=4000;group[1].speed=600;group[1].name=QString("能天使高达");group[1].attack=7000;//累加攻击√
group[1].defend=1000;
group[1].inform="攻击叠加|后期刺客";
group[2].hp=3900;group[2].speed=600;group[2].name=QString("自由");group[2].attack=7000;//进场出手机制。√
group[2].defend=1000;
group[2].inform="进场出手|前期刺客";
group[3].hp=8000;group[3].speed=350;group[3].name=QString("元祖高达");group[3].attack=3000;//设计免疫机制√
group[3].defend=4000;
group[3].inform="大招免疫|坦克";
group[4].hp=12000;group[4].speed=300;group[4].name=QString("牛高达");group[4].attack=2800;//设计嘲讽机制√
group[4].defend=3800;
group[4].inform="嘲讽|坦克";
group[5].hp=6000;group[5].speed=300;group[5].name=QString("强袭自由");group[5].attack=8000;//攻击全阵
group[5].defend=2000;
group[5].inform="大招攻击全阵|后期核心";
group[6].hp=8000;group[6].speed=400;group[6].name=QString("00Q");group[6].attack=3500;//加入控制效果√
group[6].defend=2000;
group[6].inform="大招控制|辅助";
group[7].hp=10000;group[7].speed=350;group[7].name=QString("独角兽高达");group[7].attack=3000;//可以给身后的友军加气势和攻击
group[7].defend=1500;
group[7].inform="为身后友军加气势|献祭流辅助";
group[8].hp=8000;group[8].speed=500;group[8].name=QString("利威尔");group[8].attack=5000;//加入秒杀机制√
group[8].defend=2000;
group[8].inform="大招秒杀|刺客";
group[9].hp=7000;group[9].speed=550;group[9].name=QString("00R");group[9].attack=5500;//连续出手机制√
group[9].defend=1500;
group[9].inform="连续出手两次|输出";
group[10].hp=4000;group[9].speed=500;group[10].name=QString("飞翼");group[10].attack=5500;//加入索敌血量最少机制√
group[10].defend=1500;
group[10].inform="狙击血量最少|刺客";
group[11].hp=7000;group[11].speed=400;group[11].name=QString("正义");group[11].attack=4500;//加入免控机制√
group[11].defend=2000;
group[11].inform="免控、为残血友军套免疫|辅助";
group[12].hp=7000;group[12].speed=400;group[12].name=QString("Z");group[12].attack=5000;//加入累加防御机制√
group[12].defend=2000;
group[12].inform="叠加防御|坦克";
group[13].hp=80000;group[13].speed=2400;group[13].name=QString("再生高达");group[13].attack=3000;//无机制，纯血厚。
group[13].defend=5000;
group[13].inform="80000血量|boss";

group[14].hp=5000;group[14].speed=400;group[14].name=QString("艾比安");group[14].attack=3500;//加入对向控制，和攻击控制伤害翻倍√
group[14].defend=2000;
group[14].inform="开局对向控制，攻击被控制单位伤害翻1.8倍|先手控制";
group[15].hp=7800;group[15].speed=450;group[15].name=QString("红色正义女神");group[15].attack=3500;//反击机制√
group[15].defend=1500;
group[15].inform="受攻击必反击|战士";
group[16].hp=6000;group[16].speed=300;group[16].name=QString("O高达");group[16].attack=3000;//治疗机制已经实现
group[16].defend=2000;
group[16].inform="大招治疗全阵|辅助";
group[17].hp=6000;group[17].speed=600;group[17].name=QString("迅雷");group[17].attack=4000;//降低防御√
group[17].defend=1800;
group[17].inform="攻击降低防御|输出";
group[18].hp=12000;group[18].speed=380;group[18].name=QString("神意");group[18].attack=6000;//攻击一横排，且不给对手加气势√
group[18].defend=1800;
group[18].inform="大招打一排且对手不加气势|输出";
group[19].hp=13000;group[19].speed=380;group[19].name=QString("海牛");group[19].attack=4000;
group[19].defend=3000;//海牛的技能效果是，受到的伤害如果低于2000，伤害归零。
group[19].inform="伤害格挡1700点|坦克";
group[20].hp=9000;group[20].speed=380;group[20].name=QString("沙扎比");group[20].attack=4200;
group[20].defend=2800;//沙扎比进场即带有两次免疫。
group[20].inform="进场带有两次免疫|坦克";
group[21].hp=5000;group[21].speed=480;group[21].name=QString("强袭");group[21].attack=3800;
group[21].defend=2000;
group[21].inform="根据对手种类提升自己的属性";

group[22].hp=5000;group[22].speed=580;group[22].name=QString("新安洲");group[22].attack=2800;
group[22].defend=1500;//新安洲,如果自己血量大于对面，伤害乘1.8倍，如果自己血量小于对面，自己加血2000.
group[22].inform="如果血量大于目标，伤害翻1.8倍，如果血量低于目标，自己增加一次免疫，防御增加2000";

group[23].hp=5000;group[23].speed=480;group[23].name=QString("红异端");group[23].attack=3800;
group[23].defend=2000;//如果对手血量低于50%直接斩杀
group[23].inform="目标低于一定血量直接斩杀";
//加入了海牛，红异端，沙扎比
group[24].hp=0;group[24].speed=0;group[24].name=QString("oor连续出手");group[24].attack=6500;
group[24].defend=0;
group[25].hp=10000;group[25].speed=300;group[25].name=QString("刹帝利");group[25].attack=3800;
group[25].defend=3000;//加反伤，大招能吸血。
group[25].inform="受伤会反弹，大招会吸血";
}


bool GamePage::first(int matrix[3][6]) {
    int a = 0, b = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            a += group[matrix[i][j]].speed;
        }
    }
    for (int i = 0; i < 3; i++) {
        for (int j = 3; j < 6; j++) {
            b += group[matrix[i][j]].speed;
        }
    }
    return a > b;
}//判断先手函数


//a表示攻击者序号，b表示被攻击序号，xy表示被攻击的坐标
void GamePage::attack(int a,int b,int x,int y){//attack函数需要能够包含攻击、群攻、治疗三个功能。
    qDebug()<<"出手者："<<group[a].name;
    qDebug()<<"索敌："<<group[b].name;
    if(a==21){
        if(group[b].attack>group[b].hp*0.2+group[b].defend){group[21].defend+=2000;}
        else{group[21].attack+=2000;}//强袭高达根据对手攻防类型，提升自己的攻防属性

    }

    if(a==25){group[b].defend=group[b].defend/2;}
    if(a==17){group[b].defend-=2000;}//迅雷高达破防机制
    if(a==11){group[a].controlled=0;}//实现正义免控机制
    if(b==12){group[b].defend+=1600;}//z高达加防御机制
    if(a==10){if(group[a].power>=2){group[a].attack+=50*(10000/group[b].hp)+500;group[a].power=0;}
        b=searchsmall(y);}//飞翼锁定血最少的实现，且有斩杀效果。
    if(a==7&&group[a].power>=2){//独角兽辅助的实现
        for(int i=0;i<3;i++){
            for(int j=0;j<3;j++){
                if(j>0&&MatrixA[i][j]==7&&MatrixA[i][j-1]!=0)
                {group[MatrixA[i][j-1]].attack+=2000;
                    group[MatrixA[i][j-1]].power+=2;
                    qDebug()<<group[MatrixA[i][j-1]].name<<"得到独角兽大招";
                    group[a].power=0;
                    break;
                }
            }

        }
    }
    if (group[a].controlled >0) { group[a].controlled-=1;return;}//被控制不能出手一次
    if (group[4].mock > 0 && group[4].hp > 0 && (y - 2.5) * (mocky - 2.5) > 0) { b=4; group[4].mock--; }//敌阵有嘲讽且存活，强制改目标
    if(a==3&&group[a].power>=2){group[a].immune+=2;
        group[a].power=-1;
        int IsLonely=0;
        for(int i=0;i<3;i++){
            for(int j=0;j<3;j++){
                if(MatrixA[i][j]!=0&&group[MatrixA[i][j]].hp>0){IsLonely++;}
            }

        }
        if(IsLonely==1){
            group[a].immune=1;
        }
    }//元祖的免疫实现
    if(a==4&&group[a].power>=2){group[a].mock+=3;
        group[a].defend+=2000;
        group[a].power=0;}//攻击者的嘲讽实现
    if(a==1){group[a].attack+=1200+800*group[a].power;}//能天使的攻击叠加
    if(a==11&&group[a].power>=2){int x=0;x=searchsmall(0);group[x].immune+=2;group[a].power=0;
        qDebug()<<group[x].name<<"获得正义辅助";}//正义高达能够寻找到血量最少的友军，为其套两层免疫。
    if(a==12){group[a].defend+=1000+600*group[a].power;}//z高达防御的叠加
    if(a==6&&group[a].power>=2){group[b].controlled+=2;group[a].power=-1;}//00q的控制实现

    int damage=(2000+500*group[a].power+group[a].attack*0.5)*group[a].attack/(group[a].attack+group[b].defend);//伤害计算公式

    if(a==22&&group[22].power>=2){
    if(group[a].hp<group[b].hp){damage=damage*1.8;}//新安洲根据血量关系获得增益的实现
    if(group[a].hp>group[b].hp){group[a].immune+=1;group[a].defend+=2000;}
    group[22].power=0;
    }

    if(b==19){
        damage=damage-1700;
        if(damage<0){damage=0;}

    }//海牛格挡伤害的实现
    if(a==23&&group[b].hp<=6000-group[b].defend){damage=999999;}//红异端斩杀的实现

    int form=0;

    if(a==14&&group[b].controlled>0){
        damage=damage*1.8;//艾比安高达对受控制角色伤害翻倍的实现
    }

    if(a==16&&group[a].power>=2){form=16;
        //由于是反派机，暂不考虑出现在左阵。
        for(int i=3;i<6;i++){
            for(int j=0;j<3;j++){
                if(MatrixA[j][i]!=0){
                    qDebug()<<"O高达开大了";
                    group[MatrixA[j][i]].hp+=3500;
                    qDebug()<<"O高达出手后角色名和对应的血量（逻辑）"<<group[MatrixA[j][i]].name<<" "<<group[MatrixA[j][i]].hp;
                }
            }
        }//如果是0高达，就传治疗模式。
        damage=3500;
        group[a].power=0;
        emit attackSignal(a, b,damage,group[b].hp,form);
        qDebug()<<"伤害量："<<damage;
        qDebug()<<"目标及其血量"<<group[b].name<<" "<<group[b].hp;
        updatepower();
        return;
    }


    if(a==14){damage=(2000+group[9].power*500+group[9].attack*0.5)*group[9].attack/(group[9].attack+group[b].defend);}//连续出手机制的实现

    if(a==8&&group[a].power>=2){damage=9999999;group[a].power=0;}//利威尔的秒杀实现（无法破免疫）
    if(group[b].immune>0){group[b].immune--;damage=0;}


    if(a!=18){group[b].hp-=damage;
    }//目标减少血量
    if(a==18&&group[a].power<2){group[b].hp-=damage;}



    if(group[b].hp<=0){group[b].hp=0;}//如果hp小于等于0，按0计。
    if(b==7&&group[b].hp==0){for(int i=0;i<3;i++){
            for(int j=0;j<3;j++){
                if(j>0&&MatrixA[i][j]==7&&MatrixA[i][j-1]!=0)
                {group[MatrixA[i][j-1]].attack+=2000;
                    group[MatrixA[i][j-1]].power+=2;
                    qDebug()<<group[MatrixA[i][j-1]].name<<"得到独角兽大招";
                    break;
                }
            }

        }}//独角兽阵亡直接给身后友军buff

    if(a==5&&group[a].power>=3){
        //强袭自由攻击全阵的实现
if(y>2){
        for(int i=3;i<6;i++){
            for(int j=0;j<3;j++){
                if(MatrixA[j][i]!=0&&MatrixA[j][i]!=b){
                    group[MatrixA[j][i]].hp-=damage;
                    qDebug()<<"强自打到"<<group[MatrixA[j][i]].name;
                    if(group[MatrixA[j][i]].hp<=0){group[MatrixA[j][i]].hp=0;}
                }
            }

        }}
if(y<3){
            for(int i=0;i<3;i++){
                for(int j=0;j<3;j++){
                    if(MatrixA[j][i]!=0&&MatrixA[j][i]!=b){
                        group[MatrixA[j][i]].hp-=damage;
                        if(group[MatrixA[j][i]].hp<=0){group[MatrixA[j][i]].hp=0;}
                    }
                }

            }}

        group[a].power=0;

        form=5;
    }

    if(a==18&&group[a].power>=2){//神意高达攻击一排的实现
        //神意高达群攻受嘲讽影响，应该重新写逻辑。

        //应该依据b的行数来确定敌人。
        int therow=0;

        for(int i=0;i<3;i++){
            for(int j=0;j<3;j++){
                if(MatrixA[i][j]==b){therow=i;break;}
            }


        }


        for(int j=0;j<3;j++){
            if(MatrixA[therow][j]!=0&&group[MatrixA[therow][j]].hp>=0){group[MatrixA[therow][j]].hp-=damage;
                if(group[MatrixA[therow][j]].hp<=0){group[MatrixA[therow][j]].hp=0;}
                group[MatrixA[therow][j]].power-=1;//不加气势的实现
                qDebug()<<"神意正常开大";
                qDebug()<<"神意高达出手后目标和血量逻辑"<<group[MatrixA[therow][j]].name<<" "<<group[MatrixA[therow][j]].hp;
                if(b==7&&group[b].hp==0){for(int i=0;i<3;i++){
                        for(int j=0;j<3;j++){
                            if(j>0&&MatrixA[i][j]==7&&MatrixA[i][j-1]!=0)
                            {group[MatrixA[i][j-1]].attack+=2000;
                                group[MatrixA[i][j-1]].power+=2;
                                qDebug()<<group[MatrixA[i][j-1]].name<<"得到独角兽大招";
                                break;
                            }
                        }

                    }}

            }

        }//由于是反派机，暂不考虑出现在左阵。
        group[a].power=0;
        form=18;
        qDebug()<<"神意开大了197";
    }


group[b].power+=1;
    if(group[b].power>=5){group[b].power=0;}
    group[a].power+=1;
    qDebug()<<"伤害量："<<damage;
    qDebug()<<"目标及其血量"<<group[b].name<<" "<<group[b].hp;



if(a==24){emit attackSignal(9, b,damage,group[b].hp,form);
    if(b==15){attack(15,9,1,0);qDebug()<<"正义女神反击了，正义女神血量为"<<group[15].hp;}
    updatepower();
    return;}
if(a==25&&group[a].power>=2){
    group[a].hp+=damage/2;
    group[a].power=0;
    form=25;//刹帝利吸血的实现
}

    emit attackSignal(a, b,damage,group[b].hp,form);//传输信号播放动画

if(b==15){attack(15,a,1,0);qDebug()<<"正义女神反击了，正义女神血量为"<<group[15].hp;}


        if(a==9){//00R连续出手的实现
        if(y<3){rtarget(x,24);}//如果被打的在左边，那么从右向左索敌达成连续出手
        if(y>2){ltarget(x,24);}//如果被打的在右边，那么从左向右索敌达成连续出手。
        }
        if(b==25){group[a].hp-=damage/2;//刹帝利反弹的实现
            if(group[a].hp<0){group[a].hp=0;}
        }



        updatepower();
}

void GamePage::ltarget(int x,int type){//x表示攻击者所在行数，type表示攻击者种类
    qDebug()<<"成功进入从左向右索敌函数";
bool already = 0;
int a = 0; int b = 0; int c = 0;
if (x == 0) { a = 0; b = 1; c = 2; }
if (x == 1) { a = 1; b = 0; c = 2; }
if (x == 2) { a = 2; b = 1; c = 0; }
while (already == 0) {
    for (int i = 3; i < 6; i++) { if (MatrixA[a][i] != 0 && group[MatrixA[a][i]].hp > 0) { attack(type, MatrixA[a][i], a,i); already = 1; return; } }
    for (int i = 3; i < 6; i++) {
        if (MatrixA[b][i] != 0 && group[MatrixA[b][i]].hp > 0) {
            attack(type, MatrixA[b][i], b,i); already = 1; return;
        }
    }
    for (int i = 3; i < 6; i++) {
        if (MatrixA[c][i] != 0 && group[MatrixA[c][i]].hp > 0) {
            attack(type, MatrixA[c][i], c,i); already = 1; return;
        }
    }
    if (already == 0) { qDebug()<<"241我方胜利";result=1;
        fightTimer->stop();
        emit sentResult(1);
emit sendSitu(MatrixA);
        break; }
}
}

void GamePage::rtarget(int lx, int type) {
    qDebug()<<"成功进入从右向左索敌函数";
    qDebug()<<group[type].name;
    qDebug()<<group[type].hp;
        bool already = 0;
    int a = 0; int b = 0; int c = 0;
    if (lx == 0) { a = 0; b = 1; c = 2; }
    if (lx == 1) { a = 1; b = 0; c = 2; }
    if (lx == 2) { a = 2; b = 1; c = 0; }
    while (already == 0) {
        for (int i = 2; i > -1; i--) {//i表示列数，从第二列向第一列递减，没问题。
            if (MatrixA[a][i] != 0 && group[MatrixA[a][i]].hp > 0) {
               attack(type, MatrixA[a][i], a,i); already = 1; return;
            }
        }
        for (int i = 2; i > -1; i--) {
            if (MatrixA[b][i] != 0 && group[MatrixA[b][i]].hp > 0) {
                attack(type, MatrixA[b][i], b,i); already = 1; return;
            }
        }
        for (int i = 2; i > -1; i--) {
            if (MatrixA[c][i] != 0 && group[MatrixA[c][i]].hp > 0) {
               attack(type, MatrixA[c][i], c,i); already = 1; return;
            }
        }
        if (already == 0) { qDebug()<<"337敌方胜利";result=2;
            fightTimer->stop();
            emit sentResult(2);
            break;
            }
    }
}


void GamePage::startbattle(){
    t = 0;
    u = 0;
    qDebug()<<"成功进入战斗函数";
    for(int d=0;d<3;d++){
        for(int f=0;f<6;f++){
            if(MatrixA[d][f]==2){
                group[2].attack+=6000;
                if(f<3){ltarget(d,2);}
                if(f>2){rtarget(d,2);}
group[2].attack-=6000;
            }

        }


    }//自由高达进场出手的实现


    for(int i=0;i<3;i++){
        for(int j=0;j<6;j++){
            if(MatrixA[i][j]==14){
                if(j<3){
                    for(int h=3;h<6;h++){

                        if(MatrixA[i][h]!=0){group[MatrixA[i][h]].controlled+=1;
                            qDebug()<<group[MatrixA[i][h]].name<<"控制实现";
                            break;}
                    }

                }

                if(j>2){
                    for(int h=2;h>-1;h--){

                        if(MatrixA[i][h]!=0){group[MatrixA[i][h]].controlled+=1;
                            qDebug()<<group[MatrixA[i][h]].name<<"控制实现";
                            break;}
                    }

                }



            }



        }


    }//实现艾比安的进场对向控制。


    for(int i=0;i<3;i++){
        for(int j=0;j<6;j++){
            if(MatrixA[i][j]==20){
                group[MatrixA[i][j]].immune+=2;
                break;
            }

        }


    }//实现沙扎比的自带两次免疫。



    if (first(MatrixA)) {
        while (MatrixA[lo[t].x][lo[t].y] == 0 || group[MatrixA[lo[t].x][lo[t].y]].hp <= 0) {
            t++;
            qDebug()<<"t="<<t;
            qDebug()<<"索敌";
            if (t > 8) { t = 0; }
        }
        ltarget(lo[t].x,MatrixA[lo[t].x][lo[t].y]);
        t++;
    }
    qDebug()<<"准备进入计时器开始";
fightTimer->start();




}



void GamePage::setBattleMap(int Matrix[3][6]){
    int lonely=0;;
    for(int i=0;i<3;i++){
        for(int j=3;j<6;j++){
            if(Matrix[i][j]!=0){
                lonely++;
            }
        }

    }

    for(int i=0;i<3;i++){
        for(int j=0;j<6;j++)
        {MatrixA[i][j]=Matrix[i][j];
            if(MatrixA[i][j]==13&&lonely>1){
                group[13].hp=20000;
                group[13].speed=400;
            }
        emit sendInitHp(Matrix[i][j], group[Matrix[i][j]].hp);}

        //传输信号初始化血条
    }
    qDebug()<<"gamepage矩阵传输成功";
}


void GamePage::battletick(){

    c = 0;
    while (MatrixA[ro[u].x][ro[u].y] == 0 || group[MatrixA[ro[u].x][ro[u].y]].hp <= 0) {
        u++;
        qDebug()<<"u="<<u;
        if (u > 8 && c == 1) {qDebug()<<"333我方胜利"; result=1;
            emit sentResult(1);
            emit sendSitu(MatrixA);
            fightTimer->stop();return; }
        if (u > 8) { u = 0; c=1; }
    }
    c = 0;
    rtarget(ro[u].x, MatrixA[ro[u].x][ro[u].y]);
    u++;


    countt = 0;
    while (MatrixA[lo[t].x][lo[t].y] == 0 || group[MatrixA[lo[t].x][lo[t].y]].hp <= 0) {
        t++;
        qDebug()<<"t="<<t;
        if (t > 8 && countt == 1) {qDebug()<<"347敌方胜利"; result=2;
            for(int i=0;i<3;i++){
                qDebug()<<"第二行逻辑数据"<<group[MatrixA[1][i]].name<<" "<<group[MatrixA[1][i]].hp;
            }
            emit sentResult(2);
            fightTimer->stop();return; }
        if (t > 8) { t = 0; countt=1; }
    }
    countt = 0;
    ltarget(lo[t].x, MatrixA[lo[t].x][lo[t].y]);
    t++;


}



int GamePage::searchsmall(int y){
    int record[9]={0};
    int shu=0;
    if(y>2){//y大于2，对敌阵进行寻敌。
        for(int i=0;i<3;i++){
            for(int j=3;j<6;j++){
                if(group[MatrixA[i][j]].hp>=0)
                {record[shu]=group[MatrixA[i][j]].hp;shu++;}
            }
}
 std::sort(record,record+9);


        int thetarget=1;
        for(int fg=0;fg<9;fg++){
            if(record[fg]!=0){thetarget=record[fg];break;}
        }


        for(int i=0;i<3;i++){
            for(int j=3;j<6;j++){
                if(thetarget==group[MatrixA[i][j]].hp){return MatrixA[i][j];}
            }



    }
    }

    if(y<3){
        for(int i=0;i<3;i++){
            for(int j=0;j<3;j++){
                record[shu]=group[MatrixA[i][j]].hp;shu++;
            }
        }
        std::sort(record,record+9);

        int thetarget=1;
        for(int fg=0;fg<9;fg++){
            if(record[fg]!=0){thetarget=record[fg];break;}
        }

        for(int i=0;i<3;i++){
            for(int j=0;j<3;j++){
                if(thetarget==group[MatrixA[i][j]].hp){return MatrixA[i][j];}
            }
    }
}
    return 0;
}


void GamePage::updatepower(){
    for(int i=0;i<3;i++){
        for(int j=0;j<6;j++){
            PowerMatrix[i][j]=group[MatrixA[i][j]].power;
        }
    }
    emit sendPower(PowerMatrix);
}


GamePage::~GamePage()
{
    delete ui;
}
