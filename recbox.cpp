#include "recbox.h"
#include "ui_recbox.h"
#include<recboxitem.h>
#include <QJsonObject>
#include <QJsonValue>
#include <cmath>
#include <QList>
#include <QDebug>
RecBox::RecBox(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::RecBox),
  row(1),
  col(4)
{
    ui->setupUi(this);

}

void RecBox::initRecBoxUi(QJsonArray data, int row)
{
    // 如果是两⾏，说明当前RecBox是主界⾯上的supplyMusicBox
    if(2 == row)
    {
    this->row = row;
    this->col = 8;
    }
    else
    {
        // 否则：只有⼀⾏，为主界⾯上recMusicBox
        ui->recListDown->hide();
    }
    // 图⽚保存起来
    imageList = data;
    // 默认显⽰第0组
    currentIndex = 0;
    // 计算总共有⼏组图⽚，ceil表⽰向上取整
    count = ceil(imageList.size()/col);
    // 往RecBox中添加图⽚
  createRecBoxItem();

}

RecBox::~RecBox()
{
    delete ui;
}

// 注意：必须在文件最上面包含这几个头文件！
#include <QList>
#include <QDebug>
// 如果之前 ceil 报错，别忘了 #include <cmath>

void RecBox::createRecBoxItem()
{
    // 1. 清空旧元素（翻页必须要有）
    QList<RecBoxItem*> recUpList = ui->recListUp->findChildren<RecBoxItem*>();
    for(auto e : recUpList)
    {
        ui->recListUpHLayout->removeWidget(e);
        delete e;
    }

    QList<RecBoxItem*> recDownList = ui->recListDown->findChildren<RecBoxItem*>();
    for(auto e : recDownList)
    {
        ui->recListDownHLayout->removeWidget(e);
        delete e;
    }

    // 2. 开始生成新元素
    int index = 0; // 计数器
    // 这里的 for 循环就是从 currentIndex * col 开始拿数据
    for(int i = currentIndex * col; i < col + currentIndex * col; ++i)
    {
        // 防止数据越界（比如图片不够了）
        if(i >= imageList.size())
        {
            break;
        }

        RecBoxItem* item = new RecBoxItem();

        // 设置图片和文字（注意用你自己定义的 setText 和 setImage）
        QJsonObject obj = imageList[i].toObject();
        item->setText(obj.value("text").toString());
        item->setImage(obj.value("path").toString());

        // 3. 分流（上面半排 vs 下面半排）
        if(index >= col / 2 && row == 2)
        {
            ui->recListDownHLayout->addWidget(item);
        }
        else
        {
            ui->recListUpHLayout->addWidget(item);
        }

        index++; // 计数器+1
    }
}


void RecBox::on_btUp_clicked()
{
    currentIndex--;
        if(currentIndex < 0)
        {
            currentIndex = count - 1; // 改成 count - 1 才能循环到最后一页
        }
        createRecBoxItem(); // 重新生成图片
}

void RecBox::on_btDown_clicked()
{
    currentIndex++;
        if(currentIndex >= count) // 如果翻到了最后一页之后
        {
            currentIndex = 0;     // 回到第 0 页
        }
        createRecBoxItem();
}
