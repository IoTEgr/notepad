#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QDebug>
#include <QFile>
QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
    void saveContent();
    void showContent();
    void highLight();
    void bigFont();
    void smallFont();

signals:
    void mySignal();

private slots:
    void on_btnopen_clicked();
    void on_closebtn();
    void myslot();

    void on_comboBox_currentIndexChanged(const QString &arg1);

    void on_textEdit_cursorPositionChanged();

private:
    Ui::Widget *ui;
    QFile file;
};
#endif // WIDGET_H
