#ifndef QQMUSIC_H
#define QQMUSIC_H

#include <QWidget>
#include <QJsonArray>
#include <QJsonObject>
#include <QVector>
#include <algorithm>
#include "volumetool.h"
#include<musiclist.h>
#include <QMediaPlayer>
#include <QMediaPlaylist>
#include "commonpage.h"
#include "lrcpage.h"
#include <QPropertyAnimation>
#include <QSqlDatabase>
#include <QMessageBox>
#include <QSqlError>
#include <QSqlQuery>
QT_BEGIN_NAMESPACE
namespace Ui { class QQMusic; }
QT_END_NAMESPACE

class QQMusic : public QWidget
{
    Q_OBJECT

public:
    QQMusic(QWidget *parent = nullptr);
    ~QQMusic();
     void initui();

     void onBtFormClick(int id);
     void updateLikeMusicAndPage(bool isLike, const QString& musicId); // 响应CommonPage发射updateLikeMusic信号
     void initPlayer(); // 初始化媒体对象
void connectSignalAndSlots();
void onPlayMusic(); // 播放按钮
void onPlayUpClicked(); // 上⼀曲
void onPlayDownClicked(); // 下⼀曲
void onPlaybackModeCliked(); // 播放模式设置
QJsonArray randomPiction();
// 播放模式切换槽函数
void onPlaybackModeChanged(QMediaPlaylist::PlaybackMode playbackMode);

void onPlayAll(PageType pageType);
void playAllOfCommonPage(CommonPage* commonPage, int index);
// 播放状态发⽣改变
void onPlayStateChanged();
// CommonPage中playMusicByIndex信号对应槽函数
void playMusicByIndex(CommonPage* page, int index);
void onCurrentIndexChanged(int index); // 接收切歌信号
void onDurationChanged(qint64 duration);// 歌曲持续时⻓改变时[歌曲切换]
void onPositionChanged(qint64 duration);// 播放位置改变，即持续播放时间改变
 void onMetaDataAvailableChanged(bool available);  // 元数据发生改变时

 void initSQLite();
private slots:
    void on_quit_clicked();
    void on_volume_clicked();
    void on_addLocal_clicked();
    // VolumeTool类中setMusicMuted信号对应的槽函数
    void setPlayerMuted(bool isMuted);

    // VolumeTool类中setMusicVolume信号对应的槽函数
    void setPlayerVolume(int volume);
void onMusicSliderChanged(float value); // 进度条改变
void onLrcWordClicked();
void initMusicList();
void on_min_clicked();

void on_skin_clicked();

protected:
    void mousePressEvent(QMouseEvent *event)override;
    void mouseMoveEvent(QMouseEvent* event)override;
    // 记录光标相对于窗⼝标题栏的相对距离
    QPoint dragPosition;
private:
    Ui::QQMusic *ui;
    MusicList musicList;
    // 参数num：RecBox中图⽚个数
    QJsonArray RandomPicture();
    VolumeTool* volumeTool;
    //播放器相关
    QMediaPlayer* player;
    // 要多⾸歌曲播放，以及更复杂的播放设置，需要给播放器设置媒体列表
    QMediaPlaylist* playList;
    CommonPage* currentPage;// 记住当前是哪个页面
    int currentIndex;         // 记录当前正在播放歌曲在媒体列表中的索引
    qint64 totalTime;//记录媒体源总时间
    bool isDrag; // 为true时候窗⼝才能拖拽
LrcPage* lrcPage;
QPropertyAnimation* lrcAnimation;
QSqlDatabase sqlite;
};
#endif // QQMUSIC_H
