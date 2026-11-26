#include "randomrunner.h"
#include "ui_randomrunner.h"
#include<QRandomGenerator>
RandomRunner::RandomRunner(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::RandomRunner)
{
    ui->setupUi(this);
}

int RandomRunner::getUniqueRand(){
    if(pool.isEmpty()) return 0;
    int idx = QRandomGenerator::global()->bounded(pool.size());
    int val = pool[idx];
    pool.removeAt(idx); // 拿过直接删掉，保证不重复
    if(val<13||val==24){return 0;}

    else{return val;}

}

void RandomRunner::update(){
    pool={1,2,3,4,5,6,7,8,9,10,13,14,15,16,17,18,19,20,21,22,23,24,25};//下次布阵刷新池子。

}


RandomRunner::~RandomRunner()
{
    delete ui;
}
