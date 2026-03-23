#include "mybutton.h"
#include<QDebug>
MyButton::MyButton(QWidget *perent):QPushButton(perent)
{

}

void MyButton::focusInEvent(QFocusEvent *e)
{
    qDebug()<<"666";
}

void MyButton::paintEvent(QPaintEvent *e)
{
    qDebug()<<"888";
}
