#ifndef RANDOMRUNNER_H
#define RANDOMRUNNER_H

#include <QWidget>
#include<QVector>


namespace Ui {
class RandomRunner;
}

class RandomRunner : public QWidget
{
    Q_OBJECT

public:
    explicit RandomRunner(QWidget *parent = nullptr);

    QVector<int> pool={1,2,3,4,5,6,7,8,9,10,13,14,15,16,17,18,19,20,21,22,23,24,25};//后期处理，如果抽到24，转化为0
    int getUniqueRand();

    void update();

    ~RandomRunner();

private:
    Ui::RandomRunner *ui;
};

#endif // RANDOMRUNNER_H
