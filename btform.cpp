#include "btform.h"
#include "ui_btform.h"

BtForm::BtForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::BtForm)
{
    ui->setupUi(this);

    // 设置 line1 的动画效果
    line1Animal = new QPropertyAnimation(ui->line1, "geometry", this);
    line1Animal->setDuration(1500);
    line1Animal->setKeyValueAt(0, QRect(9, 25, 3, 0));    // 底部
    line1Animal->setKeyValueAt(0.5, QRect(9, 10, 3, 15)); // 跳起
    line1Animal->setKeyValueAt(1, QRect(9, 25, 3, 0));    // 落回
    line1Animal->setLoopCount(-1);
    line1Animal->start();

    // 设置 line2 的动画效果
    line2Animal = new QPropertyAnimation(ui->line2, "geometry", this);
    line2Animal->setDuration(1600);
    line2Animal->setKeyValueAt(0, QRect(18, 25, 3, 0));
    line2Animal->setKeyValueAt(0.5, QRect(18, 10, 3, 15));
    line2Animal->setKeyValueAt(1, QRect(18, 25, 3, 0));
    line2Animal->setLoopCount(-1);
    line2Animal->start();

    // 设置 line3 的动画效果
    line3Animal = new QPropertyAnimation(ui->line3, "geometry", this);
    line3Animal->setDuration(1700);
    line3Animal->setKeyValueAt(0, QRect(27, 25, 3, 0));
    line3Animal->setKeyValueAt(0.5, QRect(27, 10, 3, 15));
    line3Animal->setKeyValueAt(1, QRect(27, 25, 3, 0));
    line3Animal->setLoopCount(-1);
    line3Animal->start();

    // 设置 line4 的动画效果
    line4Animal = new QPropertyAnimation(ui->line4, "geometry", this);
    line4Animal->setDuration(1800);
    line4Animal->setKeyValueAt(0, QRect(36, 25 ,3, 0));
    line4Animal->setKeyValueAt(0.5, QRect(36, 10, 3, 15));
    line4Animal->setKeyValueAt(1, QRect(36, 25, 3, 0));
    line4Animal->setLoopCount(-1);
    line4Animal->start();

    // 默认情况下，让这四根线藏起来！
        ui->lineBox->hide();

}

BtForm::~BtForm()
{
    delete ui;
}

void BtForm::clearBg()
{
    //清除上⼀个按钮点击的背景效果,恢复之前的样式
            ui->btStyle->setStyleSheet("#btStyle:hover{ background-color:#D8D8D8;} ");
}

int BtForm::getId()
{
    return id;
}

void BtForm::showAnimal(bool isShow)
{
    if (isShow) {
            ui->lineBox->show(); // 显示这四根线
        } else {
            ui->lineBox->hide(); // 隐藏这四根线
        }
}


void BtForm::mousePressEvent(QMouseEvent *event)
{
    // 告诉编译器不要触发警告
    (void)event;
    // ⿏标点击之后，背景变为绿⾊，⽂字变为⽩⾊
    ui->btStyle->setStyleSheet("#btStyle{ background:rgb(30,206,154);}* {color:#F6F6F6;}");
    emit click(this->id); // 发送⿏标点击信号
}



void BtForm::seticon(QString btIcon, QString content, int mid)
{

    // 设置⾃定义按钮的图⽚、⽂字、以及id
    ui->btIcon->setPixmap(QPixmap(btIcon));
    ui->btText->setText(content);
    this->id = mid;

}


