#ifndef MYBUTTON_H
#define MYBUTTON_H
#include<QPushButton>

class MyButton : public QPushButton
{
public:
    MyButton(QWidget * perent);
protected:
    void focusInEvent(QFocusEvent *e) override;
    void paintEvent(QPaintEvent *e) override;
};

#endif // MYBUTTON_H
