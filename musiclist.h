#ifndef MUSICLIST_H
#define MUSICLIST_H

#include <QVector>
#include <QUrl>
#include "music.h"
#include <QSet>

class MusicList
{
public:
    MusicList();
    void addMusicByUrl(const QList<QUrl>& urls);

    // 为了让外部能遍历，定义迭代器
    typedef QVector<Music>::iterator iterator;
    iterator begin() { return musicList.begin(); }
    iterator end() { return musicList.end(); }

    // 通过ID查找歌曲
    iterator findMusicById(const QString& musicId);
    // 所有歌曲信息更新到数据库
    void writeToDB();
    void readFromDB();
    QVector<Music> musicList;
    QSet<QString> musicPaths;
};

#endif // MUSICLIST_H
