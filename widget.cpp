#include "widget.h"
#include "ui_widget.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QShortcut>
#include <QStringConverter>

Widget::Widget(QWidget *parent)
    : QWidget(parent), ui(new Ui::Widget)
{
    ui->setupUi(this);
    this->setLayout(ui->verticalLayout);
    ui->widget_2->setLayout(ui->horizontalLayout_2);
    QObject::connect(ui->btnclose, SIGNAL(clicked()), this, SLOT(on_closebtn()));
    QObject::connect(ui->btnsave, &QPushButton::clicked, [=]()
                     { saveContent(); });
    highLight();

    ui->textEdit->setFont(QFont(QString::fromLocal8Bit("楷体"), 12));
    QShortcut *sco = new QShortcut(QKeySequence(tr("Ctrl+o", "File|Open")), this);
    connect(sco, &QShortcut::activated, [=]()
            {
        QString filedir = QFileDialog::getOpenFileName(this,tr("Open File"), "C:\\Users\\IoTEgr\\Desktop", tr("Text (*.txt)"));
        file.setFileName(filedir);
        this->setWindowTitle(filedir+"  notepad--");
        showContent(); });
    QShortcut *scs = new QShortcut(QKeySequence(tr("Ctrl+s", "File|Save")), this);
    connect(scs, &QShortcut::activated, [=]()
            { saveContent(); });
    QShortcut *scin = new QShortcut(QKeySequence(tr("Ctrl+Shift+=", "File|Save")), this);
    connect(scin, &QShortcut::activated, [=]()
            { bigFont(); });
    QShortcut *scout = new QShortcut(QKeySequence(tr("Ctrl+Shift+-", "File|Save")), this);
    connect(scout, &QShortcut::activated, [=]()
            { smallFont(); });
}

Widget::~Widget()
{
    delete ui;
}

void Widget::saveContent()
{
    if (!file.exists())
    {
        QString filedir = QFileDialog::getSaveFileName(this, tr("Save File"), "C:\\Users\\IoTEgr\\Desktop\\undefine.txt", tr("Text (*.txt)"));
        file.setFileName(filedir);
        file.close();
    }
    file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate);
    QTextStream out(&file);
    auto encOpt = QStringConverter::encodingForName(ui->comboBox->currentText().toStdString().c_str());
    if (encOpt.has_value())
        out.setEncoding(encOpt.value());
    out << ui->textEdit->toPlainText();
    file.close();
}

void Widget::showContent()
{
    file.open(QIODevice::ReadOnly | QIODevice::Text);
    QTextStream in(&file);
    auto encOpt = QStringConverter::encodingForName(ui->comboBox->currentText().toStdString().c_str());
    if (encOpt.has_value())
        in.setEncoding(encOpt.value());
    ui->textEdit->setText(in.read(file.size()));
    file.close();
}

void Widget::highLight()
{
    QList<QTextEdit::ExtraSelection> extraSelections;
    QTextEdit::ExtraSelection ext;
    ext.cursor = ui->textEdit->textCursor();
    ext.format.setBackground(QBrush(QColor(0x50, 0x50, 0x50, 125), Qt::SolidPattern));
    ext.format.setProperty(QTextFormat::FullWidthSelection, true);
    extraSelections.append(ext);
    ui->textEdit->setExtraSelections(extraSelections);
}

void Widget::bigFont()
{
    QFont font = ui->textEdit->font();
    font.setPointSize(font.pointSize() + 1);
    font.setFamily(QString::fromLocal8Bit("楷体"));
    qDebug() << font.pointSize();
    ui->textEdit->setFont(font);
}

void Widget::smallFont()
{
    QFont font = ui->textEdit->font();
    font.setPointSize(font.pointSize() - 1);
    font.setFamily(QString::fromLocal8Bit("楷体"));
    qDebug() << font.pointSize();
    ui->textEdit->setFont(font);
}

void Widget::on_btnopen_clicked()
{
    QString filedir = QFileDialog::getOpenFileName(this, tr("Open File"), "C:\\Users\\IoTEgr\\Desktop", tr("Text (*.txt)"));
    file.setFileName(filedir);
    this->setWindowTitle(filedir + "  notepad--");
    showContent();
}

void Widget::on_closebtn()
{
    if (!file.exists())
    {
        QMessageBox msgBox;
        msgBox.setText(QString::fromLocal8Bit("是否要将更改保存到: undefined.txt?"));
        msgBox.setStandardButtons(QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
        msgBox.setButtonText(QMessageBox::Save, QString::fromLocal8Bit("保存"));
        msgBox.setButtonText(QMessageBox::Discard, QString::fromLocal8Bit("不保存"));
        msgBox.setButtonText(QMessageBox::Cancel, QString::fromLocal8Bit("取消"));
        msgBox.setWindowTitle("notepad--");
        msgBox.setDefaultButton(QMessageBox::Save);
        int ret = msgBox.exec();
        switch (ret)
        {
        case QMessageBox::Save:
            saveContent();
            break;
        case QMessageBox::Discard:
            ui->textEdit->setText("");
            this->setWindowTitle("notepad--");
            break;
        case QMessageBox::Cancel:
            break;
        }
    }
    else
    {
        ui->textEdit->setText("");
        this->setWindowTitle("notepad--");
    }
}

void Widget::myslot()
{
    qDebug() << "nb";
}

void Widget::on_comboBox_currentIndexChanged(const QString &arg1)
{
    showContent();
}

void Widget::on_textEdit_cursorPositionChanged()
{
    char content[19];
    sprintf(content, "行%d, 列%d", ui->textEdit->textCursor().blockNumber() + 1, ui->textEdit->textCursor().columnNumber() + 1);
    ui->label_2->setText(QString::fromLocal8Bit(content));
    highLight();
}
