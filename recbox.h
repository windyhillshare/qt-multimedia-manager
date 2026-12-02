#ifndef RECBOX_H
#define RECBOX_H

#include <QWidget>
#include <QJsonArray>
#include "recboxitem.h"
namespace Ui {
class RecBox;
}

class RecBox : public QWidget
{
    Q_OBJECT

public:
    explicit RecBox(QWidget *parent = nullptr);
void initRecBoxUi(QJsonArray data, int row);
    ~RecBox();
void createRecBoxItem(); // 核心创建函数
private slots:
void on_btUp_clicked();

void on_btDown_clicked();

private:
    Ui::RecBox *ui;
    int row; // 记录当前RecBox实际总⾏数
    int col; // 记录当前RecBox实际每⾏有⼏个元素
    QJsonArray imageList; // 保存界⾯上的图⽚, ⾥⾯实际为key、value键
    int currentIndex; // 标记当先显⽰第⼏组图⽚和推荐信息
    int count; // 标记imageList中元素按照col分组总数
};

#endif // RECBOX_H
