#include "qqmusic.h"
#include "ui_qqmusic.h"


#include <QMouseEvent>
#include <QDebug>
#include <QGraphicsDropShadowEffect>
#include <QJsonObject>
#include <QJsonArray>
#include <QFileDialog>
#include <QMessageBox>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QPropertyAnimation>
#include <QDir>
#include <QMenu>

QQMusic::QQMusic(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::QQMusic)
     , currentIndex(-1)
{
    ui->setupUi(this);
   initui();// 窗⼝控件的初始化⼯作
  initSQLite();// 初始化数据库
   initPlayer(); // 初始化播放器
   connectSignalAndSlots();// 关联所有信号和槽
   // 加载数据库歌曲⽂件
   initMusicList();
}

QQMusic::~QQMusic()
{
    delete ui;
}

void QQMusic::onPlayUpClicked()//上一首
{
playList->previous();
}
void QQMusic::onPlayDownClicked()//下一首
{
    playList->next();
}


void QQMusic::initPlayer()
{
// 创建播放器
player = new QMediaPlayer(this);
// 创建播放列表
playList = new QMediaPlaylist(this);
// 设置播放模式：默认为循环播放
playList->setPlaybackMode(QMediaPlaylist::Loop);
// 将播放列表设置给播放器
player->setPlaylist(playList);
// 默认⾳量⼤⼩设置为20
player->setVolume(20);
// 设置播放模式
connect(ui->playMode, &QPushButton::clicked, this,&QQMusic::onPlaybackModeCliked);
// 播放列表的模式放⽣改变时的信号槽关联
connect(playList, &QMediaPlaylist::playbackModeChanged, this,&QQMusic::onPlaybackModeChanged);
// 播放状态改变时：暂停和播放之间切换
connect(player, &QMediaPlayer::stateChanged, this,&QQMusic::onPlayStateChanged);
// 播放列表项发⽣改变，此时将播放⾳乐收藏到历史记录中
connect(playList, &QMediaPlaylist::currentIndexChanged, this, &QQMusic::onCurrentIndexChanged);
// 媒体持续时⻓更新，即：⾳乐切换，时⻓更新，界⾯上时间也要更新
connect(player, &QMediaPlayer::durationChanged, this,&QQMusic::onDurationChanged);
// 播放位置发⽣改变，即已经播放时间更新
connect(player, &QMediaPlayer::positionChanged, this,&QQMusic::onPositionChanged);
// 关联QMediaPlayer::metaDataAvailableChanged
connect(player, &QMediaPlayer::metaDataAvailableChanged, this, &QQMusic::onMetaDataAvailableChanged);
}
void QQMusic::initui()
{
    this->setWindowFlag(Qt::FramelessWindowHint);

    // 设置窗⼝背景透明
    this->setAttribute(Qt::WA_TranslucentBackground);
    setWindowIcon(QIcon(":/images/tubiao.png")); // 设置主窗⼝图标
    ui->max->setEnabled(false);
    // 给窗⼝设置阴影效果
    QGraphicsDropShadowEffect* shadowEffect = new QGraphicsDropShadowEffect(this);
    shadowEffect->setOffset(0,0); // 设置阴影偏移
    shadowEffect->setColor("#000000"); // 设置阴影颜⾊：⿊⾊
    shadowEffect->setBlurRadius(10); // 设置阴影的模糊半径
    this->setGraphicsEffect(shadowEffect);

    //
    ui->rec->seticon(":/images/rec.png", "推荐", 1);
    ui->music->seticon(":/images/music.png", "⾳乐馆", 2);
    ui->audio->seticon(":/images/radio.png", "电台", 3);
    ui->like->seticon(":/images/like.png", "我喜欢", 4);
    ui->local->seticon(":/images/local.png", "本地下载", 5);
    ui->recent->seticon(":/images/recent.png", "最近播放", 6);
    // 1. 设置随机数种子
        srand(time(NULL));

        // 2. 把造好的数据分别喂给上下两个盒子
        // 注意：确保你的 UI 里，上面那个盒子名字叫 recMusicBox，下面的叫 supplyMusicBox
        // 另外，你头文件里定义的函数叫 RandomPicture()，教程里叫 randomPiction()，别调错了
        ui->recMusicBox->initRecBoxUi(RandomPicture(), 1);
        ui->supplyMusicBox->initRecBoxUi(RandomPicture(), 2);

        // 设置我喜欢、本地⾳乐、最近播放⻚⾯
        // 设置CommonPage的信息

        ui->likePage->setCommonPageUI("我喜欢", ":/images/ilikebg.png");

        ui->localPage->setCommonPageUI("本地⾳乐", ":/images/localbg.png");

        ui->recentPage->setCommonPageUI("最近播放", ":/images/recentbg.png");

        // 播放控制区按钮图标设定
        ui->play->setIcon(QIcon(":/images/play_2.png")); // 默认为暂停图标
        ui->playMode->setIcon(QIcon(":/images/shuffle_2.png")); // 默认为随机播放

        // 创建⾳量调节窗⼝对象并挂到对象树
        volumeTool = new VolumeTool(this);
        // 将localPage设置为当前⻚⾯
        ui->stackedWidget->setCurrentIndex(4);
            currentPage = ui->localPage;
            // 创建lrc歌词窗⼝
            lrcPage = new LrcPage(this);
            lrcPage->setGeometry(8,10,lrcPage->width(),lrcPage->height());
            lrcPage->hide();
            // lrcPage添加动画效果
            lrcAnimation = new QPropertyAnimation(lrcPage, "geometry", this);
            lrcAnimation->setDuration(250);
            lrcAnimation->setStartValue(QRect(10, 10+lrcPage->height(),
            lrcPage->width(), lrcPage->height()));
            lrcAnimation->setEndValue(QRect(10, 10, lrcPage->width(), lrcPage->height()));
}
void QQMusic::onPlaybackModeCliked()
{
    // 播放模式是针对播放列表的
    // 播放模式⽀持：循环播放、随机播放、单曲循环三种模式
    if(playList->playbackMode() == QMediaPlaylist::Loop)
    {
    // 列表循环
    ui->playMode->setToolTip("随机播放");
    playList->setPlaybackMode(QMediaPlaylist::Random);
    }
    else if(playList->playbackMode() == QMediaPlaylist::Random)
    {
    // 随机播放
    ui->playMode->setToolTip("单曲循环");
    playList->setPlaybackMode(QMediaPlaylist::CurrentItemInLoop);
    }
    else if(playList->playbackMode() == QMediaPlaylist::CurrentItemInLoop)
    {
    ui->playMode->setToolTip("列表循环");playList->setPlaybackMode(QMediaPlaylist::Loop);
    }
    else
    {
    qDebug()<<"播放模式错误";
    }
}

void QQMusic::onPlaybackModeChanged(QMediaPlaylist::PlaybackMode playbackMode)
{
    if(playbackMode == QMediaPlaylist::Loop)
    {
    ui->playMode->setIcon(QIcon(":/images/list_play.png"));
    }
    else if(playbackMode == QMediaPlaylist::Random)
    {
    ui->playMode->setIcon(QIcon(":/images/shuffle_2.png"));
    }
    else if(playbackMode == QMediaPlaylist::CurrentItemInLoop)
    {
    ui->playMode->setIcon(QIcon(":/images/single_play.png"));
    }
    else
    {
    qDebug()<<"暂不⽀持该模式";
    }
}
void QQMusic::onBtFormClick(int id)
{
    // 1. 获取当前页面所有 BtForm 按钮类型的对象
    QList<BtForm*> buttonList = this->findChildren<BtForm*>();

    // 2. 遍历所有对象
    for (BtForm* btItem : buttonList)
    {
        if (id != btItem->getId())
        {
            btItem->clearBg();         // 清除背景色
            btItem->showAnimal(false); // 隐藏其他按钮的动画
        }
        else
        {
            btItem->showAnimal(true);  // 显示当前点中的按钮的动画
        }
    }
    // 3. 设置当前栈空间显示页面
    ui->stackedWidget->setCurrentIndex(id - 1);
    // 点击btForm时，窗⼝不能拖拽
    isDrag = false;
}


//
void QQMusic::connectSignalAndSlots()
{

// ⾃定义的btFrom按钮点击信号，当btForm点击后，设置对应的堆叠窗⼝
connect(ui->rec, &BtForm::click, this, &QQMusic::onBtFormClick);
connect(ui->music, &BtForm::click, this, &QQMusic::onBtFormClick);
connect(ui->audio, &BtForm::click, this, &QQMusic::onBtFormClick);
connect(ui->like, &BtForm::click, this, &QQMusic::onBtFormClick);
connect(ui->local, &BtForm::click, this, &QQMusic::onBtFormClick);
connect(ui->recent, &BtForm::click, this, &QQMusic::onBtFormClick);
// 关联CommonPage发射的updateLikeMusic信号

// 收藏或者不收藏处理
connect(ui->likePage, &CommonPage::updataLikeMusic, this, &QQMusic::updateLikeMusicAndPage);
connect(ui->localPage, &CommonPage::updataLikeMusic, this, &QQMusic::updateLikeMusicAndPage);
connect(ui->recentPage, &CommonPage::updataLikeMusic, this, &QQMusic::updateLikeMusicAndPage);
// 播放控制区的信号和槽函数关联
connect(ui->play, &QPushButton::clicked, this, &QQMusic::onPlayMusic);
connect(ui->playPrev, &QPushButton::clicked, this,&QQMusic::onPlayUpClicked);
connect(ui->playNext, &QPushButton::clicked, this,&QQMusic::onPlayDownClicked);
// 关联播放所有的信号和槽函数
connect(ui->likePage, &CommonPage::playAll, this, &QQMusic::onPlayAll);
connect(ui->localPage, &CommonPage::playAll, this, &QQMusic::onPlayAll);
connect(ui->recentPage, &CommonPage::playAll, this, &QQMusic::onPlayAll);
// 处理likePage、localPage、recentPage中ListItemBox双击
connect(ui->likePage, &CommonPage::playMusicByIndex, this,
&QQMusic::playMusicByIndex);
connect(ui->localPage, &CommonPage::playMusicByIndex, this,
&QQMusic::playMusicByIndex);
connect(ui->recentPage, &CommonPage::playMusicByIndex, this,
&QQMusic::playMusicByIndex);
// 处理静音
connect(volumeTool, &VolumeTool::setMusicMuted, this, &QQMusic::setPlayerMuted);

// 处理音量大小
connect(volumeTool, &VolumeTool::setMusicVolume, this, &QQMusic::setPlayerVolume);

// 进度条拖拽
connect(ui->progressBar, &MusicSlider::setMusicSliderPositon, this,&QQMusic::onMusicSliderChanged);
// 显⽰歌词窗⼝
connect(ui->lrcWord, &QPushButton::clicked, this,&QQMusic::onLrcWordClicked);
}

void QQMusic::onPlayMusic()
{
    qDebug()<<"播放按钮点击";
    if(player->state() == QMediaPlayer::PlayingState){
    // 如果是歌曲正在播放中，按下播放键，此时应该暂停播放
    player->pause();
    }
    else if(player->state() == QMediaPlayer::PausedState)
    {
    // 如果是暂停状态，按下播放键，继续开始播放
    player->play();
    }
    else if(player->state() == QMediaPlayer::StoppedState)
    {
    player->play();
    }
}


// 设置随机图⽚【歌曲的图⽚】
QJsonArray QQMusic::RandomPicture()
{
// 推荐⽂本 + 推荐图⽚路径
QVector<QString> vecImageName;
vecImageName<<"001.png"<<"003.png"<<"004.png"<<"005.png"<<"006.png"
<<"007.png"
<<"008.png"<<"009.png"<<"010.png"<<"011.png"<<"012.png"
<<"013.png"
<<"014.png"<<"015.png"<<"016.png"<<"017.png"<<"018.png"
<<"019.png"
<<"020.png"<<"021.png"<<"022.png"<<"023.png"<<"024.png"
<<"025.png"
<<"026.png"<<"027.png"<<"028.png"<<"029.png"<<"030.png"
<<"031.png"
<<"032.png"<<"033.png"<<"034.png"<<"035.png"<<"036.png"
<<"037.png"
<<"038.png"<<"039.png"<<"040.png";
std::random_shuffle(vecImageName.begin(), vecImageName.end());
// 001.png
// path: ":/images/rec/"+vecImageName[i];
// text: "推荐-001"
QJsonArray objArray;
for(int i = 0; i < vecImageName.size(); ++i)
{
QJsonObject obj;
obj.insert("path", ":/images/rec/"+vecImageName[i]);
// arg(i, 3, 10, QCchar('0'))
// i：要放⼊%1位置的数据
// 3: 三位数
// 10：表⽰⼗进制数
// QChar('0')：数字不够三位，前⾯⽤字符'0'填充
QString strText = QString("推荐-%1").arg(i, 3, 10, QChar('0'));
obj.insert("text", strText);
objArray.append(obj);
}
return objArray;
}


void QQMusic::on_quit_clicked()
{
    // 更新数据库
    musicList.writeToDB();
    // 关闭数据库连接
    sqlite.close();
    // 关闭窗⼝
    close();
}

void QQMusic::mousePressEvent(QMouseEvent *event)
{
    if(event->button()==Qt::LeftButton){
        isDrag = true;
        dragPosition = event->globalPos() - frameGeometry().topLeft();
        return;
}
    QWidget::mousePressEvent(event);
}

void QQMusic::mouseMoveEvent(QMouseEvent *event)
{
    if(event->buttons() == Qt::LeftButton&& isDrag)
    {
    // 根据⿏标移动更新窗⼝位置
    move(event->globalPos() - dragPosition);
    return;
    }
    QWidget::mouseMoveEvent(event);
}

void QQMusic::on_volume_clicked()
{
// 先要调整窗⼝的显⽰位置，否则该窗⼝在主窗⼝的左上⻆
// 1. 获取该按钮左上⻆的图标
QPoint point = ui->volume->mapToGlobal(QPoint(0,0));
// 2. 计算volume窗⼝的左上⻆位置
// 让该窗⼝显⽰在⿏标点击的正上⽅
// ⿏标位置：减去窗⼝宽度的⼀半，以及⾼度恰巧就是窗⼝的左上⻆
QPoint volumeLeftTop = point - QPoint(volumeTool->width()/2, volumeTool->height());
// 微调窗⼝位置
volumeLeftTop.setY(volumeLeftTop.y()+35);
volumeLeftTop.setX(volumeLeftTop.x()+15);
// 3. 移动窗⼝位置
volumeTool->move(volumeLeftTop);
// 4. 将窗⼝显⽰出来
volumeTool->show();
}



void QQMusic::on_addLocal_clicked()
{
    // 1. 创建⼀个⽂件对话框
    QFileDialog fileDialog(this);
    fileDialog.setWindowTitle("添加本地⾳乐");
    // 2. 创建⼀个打开格式的⽂件对话框
    fileDialog.setAcceptMode(QFileDialog::AcceptOpen);
    // 3. 设置对话框模式
    // 只能选择⽂件，并且⼀次性可以选择多个存在的⽂件
    fileDialog.setFileMode(QFileDialog::ExistingFiles);
    // 4. 设置对话框的MIME过滤器
    QStringList mimeList;
    mimeList<<"application/octet-stream";
    fileDialog.setMimeTypeFilters(mimeList);
    // 5. 设置对话框默认的打开路径,设置⽬录为当前⼯程所在⽬录
    QDir dir(QDir::currentPath());
    dir.cdUp();
    QString musicPath = dir.path()+"/QQMusic/musics/";
    fileDialog.setDirectory(musicPath);
    // 6. 显⽰对话框，并接收返回值
    // 模态对话框, exec内部是死循环处理
    if(fileDialog.exec() == QFileDialog::Accepted)
    {
    // 切换到本地⾳乐界⾯，因为加载完的⾳乐需要在本地⾳乐界⾯显⽰
    ui->stackedWidget->setCurrentIndex(4);
    // 获取对话框的返回值
    QList<QUrl> urls = fileDialog.selectedUrls();
    // 拿到歌曲⽂件后，将歌曲⽂件交由musicList进⾏管理
        musicList.addMusicByUrl(urls);
        // 更新到本地⾳乐列表
        ui->localPage->reFresh(musicList);
        //将localPage中的歌曲添加到媒体播放列表中
        ui->localPage->addMusicToPlaylist(musicList,playList);

    }
}


void QQMusic::updateLikeMusicAndPage(bool isLike, const QString &musicId)
{
// 1. 找到该⾸歌曲，并更新对应Music对象信息
auto it = musicList.findMusicById(musicId);
if(it != musicList.end())
{
it->setIsLike(isLike);
}
// 2. 通知三个⻚⾯更新⾃⼰的数据
ui->likePage->reFresh(musicList);
ui->localPage->reFresh(musicList);
ui->recentPage->reFresh(musicList);
}

void QQMusic::onPlayAll(PageType pageType)
{
CommonPage* page = nullptr;
switch(pageType)
{
case PageType::LIKE_PAGE:
page = ui->likePage;
break;
case PageType::LOCAL_PAGE:
page = ui->localPage;
break;
case PageType::HISTORY_PAGE:
page = ui->recentPage;
break;
default:
qDebug()<<"扩展";
}
// 从当前⻚⾯的零号位置开始播放
playAllOfCommonPage(page, 0);
}

void QQMusic::playAllOfCommonPage(CommonPage *commonPage, int index)
{
    if(!commonPage) return;
        currentPage = commonPage; // 【动态更新】
// 播放page所在⻚⾯的⾳乐
// 将播放列表先清空，否则⽆法播放当前CommonPage⻚⾯的歌曲
// 另外：该⻚⾯⾳乐不⼀定就在播放列表中，因此需要先将该⻚⾯⾳乐添加到播放列表
playList->clear();
// 将当前⻚⾯歌曲添加到播放列表
commonPage->addMusicToPlaylist(musicList, playList);
// 设置当前播放列表的索引
playList->setCurrentIndex(index);
// 播放
player->play();
}

void QQMusic::onPlayStateChanged()
{
    qDebug()<<"播放状态改变";
    if(player->state() == QMediaPlayer::PlayingState)
    {
    // 播放状态
    ui->play->setIcon(QIcon(":/images/play_on.png"));
    }
    else
    {
    // 暂停状态
    ui->play->setIcon(QIcon(":/images/play3.png"));
    }
}

void QQMusic::playMusicByIndex(CommonPage *page, int index)
{
    playAllOfCommonPage(page, index);
}

void QQMusic::onCurrentIndexChanged(int index)
{
    currentIndex = index;
    // 由于CommonPage页面中的歌曲和正在播放的播放列表中的歌曲的先后次序是相同的
    // 知道歌曲在playlist中的索引之后，直接到CommonPage中获取
    // 注意：playlist中的歌曲就是根据CommonPage中的musicOfPage加载
    QString musicId = currentPage->getMusicIdByIndex(index);

    // 本意是想要通过索引拿到歌曲，然后修改歌曲的isHistory属性
    auto it = musicList.findMusicById(musicId);
    if(it != musicList.end())
    {
        it->setIsHistory(true);
    }

    ui->recentPage->reFresh(musicList);
}

void QQMusic::onDurationChanged(qint64 duration)
{
    totalTime = duration;
    // duration为歌曲的总时长,单位为毫秒
    // 需要将整形的总时长转换为min:sec
    // 分：duration/1000/60;
    // 秒：duration/1000%60;
    ui->totalTime->setText(QString("%1:%2").arg(duration/1000/60, 2, 10, QChar('0'))
                           .arg(duration/1000%60, 2, 10, QChar('0')));
}

void QQMusic::onPositionChanged(qint64 position)
{
    // 更新当前播放时间
    ui->currentTime->setText(QString("%1:%2").arg(position/1000/60, 2, 10, QChar('0'))
                                             .arg(position/1000%60, 2, 10, QChar('0')));

    // 更新进度条的位置
    ui->progressBar->setStep(position/(float)totalTime);
    // 在歌词界面同步显示歌词
    if(currentIndex >= 0)
    {
        lrcPage->showLrcWordLine(position);
    }

}
void QQMusic::setPlayerMuted(bool isMuted)
{
    player->setMuted(isMuted);
}

void QQMusic::setPlayerVolume(int volume)
{
    player->setVolume(volume);
}

void QQMusic::onMusicSliderChanged(float ration)
{
    // 根据进度条与总宽度的比率，更新当前播放时间
    qint64 duration = totalTime*ration;
    ui->currentTime->setText(QString("%1:%2").arg(duration/1000/60, 2, 10, QChar('0'))
                                             .arg(duration/1000%60, 2, 10, QChar('0')));

    // 时间修改了之后，播放时间也需要修改
    player->setPosition(duration);
}

void QQMusic::onLrcWordClicked()
{
    lrcPage->show();
    lrcAnimation->start();
}

void QQMusic::initMusicList()
{
    // 1. 从数据库读取歌曲信息
    musicList.readFromDB();
    // 2. 更新CommonPage⻚⾯
    // 设置CommonPage的信息
    ui->likePage->setMusicListType(PageType::LIKE_PAGE);
    ui->likePage->reFresh(musicList);
    ui->localPage->setMusicListType(PageType::LOCAL_PAGE);
    ui->localPage->reFresh(musicList);
    ui->recentPage->setMusicListType(PageType::HISTORY_PAGE);
    ui->recentPage->reFresh(musicList);
}
void QQMusic::onMetaDataAvailableChanged(bool available)
{
    (int)(available);
    // 歌曲名称、歌曲作者直接到Musci对象中获取
    // 此时需要知道媒体源在播放列表中的索引
    QString musicId = currentPage->getMusicIdByIndex(currentIndex);
    auto it = musicList.findMusicById(musicId);

    QString musicName("未知歌曲");
    QString musicSinger("歌手位置");
    if(it != musicList.end())
    {
        musicName = it->getMusicName();
        musicSinger = it->getMusicSinger();
    }

    ui->musicName->setText(musicName);
    ui->musicSinger->setText(musicSinger);

    // 获取封面图，通过元数据来获取
    QVariant coverimage = player->metaData("ThumbnailImage");
    if(coverimage.isValid())
    {
        QImage image = coverimage.value<QImage>();
        ui->musicCover->setPixmap(QPixmap::fromImage(image));
        currentPage->setMusicImage(QPixmap::fromImage(image));
    }
    else
    {
        qDebug()<<"歌曲没有封面图";
        // 可以设置默认图片
        QString path = ":/images/rec/001.png";
        ui->musicCover->setPixmap(path);
        currentPage->setMusicImage(path);
    }
    ui->musicCover->setScaledContents(true);
    // 解析歌曲的LRC歌词
    if(it != musicList.end())
    {
        // 获取lrc文件的路径
        QString lrcPath = it->getLrcFilePath();

        // 解析lrc文件
        lrcPage->parseLrcFile(lrcPath);
    }

}

void QQMusic::initSQLite()
{
    // 1. 进行数据库驱动加载
    sqlite = QSqlDatabase::addDatabase("QSQLITE");

    // 2. 设置数据库名称
    sqlite.setDatabaseName("QQMusic.db");

    // 3. 打开
    if(!sqlite.open())
    {
        QMessageBox::critical(this, "QQMusic", "数据库打开失败!!!");
        return;
    }

    qDebug()<<"QQMusic数据库连接成功";

    // 4. 创建表
    QString sql = "CREATE TABLE IF NOT EXISTS MusicInfo(\
                      id INTEGER PRIMARY KEY AUTOINCREMENT,\
                      musicId varchar(50) UNIQUE,\
                      musicName varchar(50),\
                      musicSinger varchar(50), \
                      albumName varchar(50),\
                      musicUrl varchar(256),\
                      duration BIGINT,\
                      isLike INTEGER,\
                      isHistory INTEGER)";

    QSqlQuery query;
    if(!query.exec(sql))
    {
        QMessageBox::critical(this, "QQMusic", "初始化错误!!!");
        return;
    }

    qDebug()<<"QQMusic表创建成功!!!";
    }





void QQMusic::on_min_clicked()
{
    showMinimized();
}

void QQMusic::on_skin_clicked()
{

    QMessageBox::information(this, "温馨提⽰", "暂不支持");

}
