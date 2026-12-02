#ifndef BTFORM_H
#define BTFORM_H
#include<QPropertyAnimation>
#include <QWidget>

namespace Ui {
class BtForm;
}

class BtForm : public QWidget
{
    Q_OBJECT

public:
    explicit BtForm(QWidget *parent = nullptr);
    ~BtForm();



// 设置图标 ⽂字 id
void seticon(QString btIcon,QString content,int mid);
// 清除上⼀次按钮点击留下的样式
void clearBg();
// 获取id
int getId();
// 控制动画（lineBox）显示或隐藏
void showAnimal(bool isShow);
protected:
// ⿏标点击事件
virtual void mousePressEvent(QMouseEvent *event);

signals:
    void click(int id);

private:
    Ui::BtForm *ui;
     int id = 0;  // 按钮id：该按钮对应的page⻚
    QPropertyAnimation* line1Animal;
     QPropertyAnimation* line2Animal;
      QPropertyAnimation* line3Animal;
       QPropertyAnimation* line4Animal;


};

#endif // BTFORM_H
