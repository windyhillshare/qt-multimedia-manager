#include "recboxitem.h"
#include "ui_recboxitem.h"

#include <QPropertyAnimation>
#include <QDebug>
RecBoxItem::RecBoxItem(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::RecBoxItem)
{
    ui->setupUi(this);
    // 拦截事件处理器时，⼀定要安装事件拦截器
    ui->musicImageBox->installEventFilter(this);
}

RecBoxItem::~RecBoxItem()
{
    delete ui;
}

bool RecBoxItem::eventFilter(QObject *watched, QEvent *event)
{
    // 注意：recItem上有⼀个按钮，当⿏标放在按钮上时在开启动画
    if(watched == ui->musicImageBox)
    {
    // 拦截⿏标进⼊事件
    if(event->type() == QEvent::Enter)
    {
    QPropertyAnimation* animation = new QPropertyAnimation(ui->musicImageBox, "geometry");
    animation->setDuration(100);
    animation->setStartValue(QRect(9,10, ui->musicImageBox->width(),ui->musicImageBox->height()));
    animation->setEndValue(QRect(9, 0,  ui->musicImageBox->width(), ui->musicImageBox->height()));
    animation->start();
    // 注意：动画结束的时候会触发finished信号，拦截到该信号，销毁animation
    connect(animation, &QPropertyAnimation::finished, this, [=](){
    delete animation;
    });
    return true;
    }else if(event->type() == QEvent::Leave)
    {
    // 拦截⿏标离开事件
    QPropertyAnimation* animation = new QPropertyAnimation(ui->musicImageBox, "geometry");
    animation->setDuration(150);
    animation->setStartValue(QRect(9,0,ui->musicImageBox->width(),ui->musicImageBox->height()));
    animation->setEndValue(QRect(9, 10, ui->musicImageBox->width(), ui->musicImageBox->height()));
    animation->start();
    // 注意：动画结束的时候会触发finished信号，拦截到该信号，销毁animation
    connect(animation, &QPropertyAnimation::finished, this, [=](){
    delete animation;
    });
    return true;
    }
    }
    return QObject::eventFilter(watched, event);
}

void RecBoxItem::setText(const QString &text)
{
    ui->recBoxItemText->setText(text);
}

void RecBoxItem::setImage(const QString &Imagepath)
{
    QString imgStyle = "border-image:url("  +  Imagepath +   ");";
    ui->recMusicImage->setStyleSheet(imgStyle);
}

