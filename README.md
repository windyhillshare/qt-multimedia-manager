# 基于 Qt/C++ 的桌面多媒体数据管理客户端

一个使用 Qt5 / C++11 开发的桌面端多媒体文件管理与播放软件。项目采用模块化设计，实现了音视频文件的加载解析、界面交互、播放引擎控制与本地数据持久化。

> 技术栈：**C++11 · Qt5 Widgets · QSS · SQLite · QMediaPlayer · CMake/qmake**

---

## 功能特性

- **模块化 UI 架构**：基于 QWidget 嵌套与四种布局管理器（水平/垂直/栅格/表单）构建 Head/Body 主框架，窗口缩放自适应；使用 QStackedWidget 实现多页面无缝切换，避免多窗口反复创建销毁的内存开销
- **自定义控件与 QSS 美化**：使用 QSS 实现换肤、圆角、悬浮效果；通过 Promote 机制集成自定义控件，重写鼠标事件实现无边框窗口拖拽与进度条拖拽定位（Seek）
- **数据与视图解耦**：设计独立的数据模型（Music）与管理器（MusicList），通过信号槽跨类多级转发配合 Lambda 表达式，解耦底层数据更新与 UI 渲染
- **播放引擎**：基于 QMediaPlayer / QMediaPlaylist 实现播放控制、进度同步、LRC 歌词高亮与动态封面渲染
- **数据持久化**：SQLite 存储收藏与播放历史，QSqlQuery 预处理语句防 SQL 注入；QSet 哈希表实现文件路径均摊 O(1) 去重

## 技术亮点

| 模块 | 实现要点 |
|------|---------|
| UI 架构 | 布局管理器嵌套、QStackedWidget 多页面切换 |
| 自定义控件 | Promote 提升机制、mousePressEvent/mouseMoveEvent 重写 |
| 界面美化 | QSS 样式表、一键换肤、悬浮动画 |
| 架构设计 | MVC 思想、信号槽跨类转发、Lambda 解耦 |
| 数据存储 | SQLite 预处理语句、QSet O(1) 去重 |

## 开发环境

- Qt 5.14.0 (MinGW 64-bit)
- C++11
- qmake 构建

## 构建与运行

```bash
# 用 Qt Creator 打开 QQmusic.pro，构建并运行
# 或命令行：
qmake QQmusic.pro
mingw32-make
```

## 项目结构

```
.
├── main.cpp              # 程序入口
├── qqmusic.*             # 主窗口，界面组装与信号槽连接
├── music.*               # 数据模型
├── musiclist.*           # 播放列表管理器
├── commonpage.*          # 通用页面
├── lrcpage.*             # 歌词页面
├── musicslider.*         # 自定义进度条控件
├── volumetool.*          # 音量控件
├── recbox.*              # 推荐模块
├── btform.*              # 底部控制栏
├── images/               # 界面资源
└── QQmusic.pro           # qmake 项目配置
```

---

作者：王军伟 · 中国民航大学 飞行器制造工程 2023 届
