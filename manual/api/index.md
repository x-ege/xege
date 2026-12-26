# API 参考

使用 `#include <graphics.h>` 可直接调用下列接口。使用 `#include <ege.h>` 时，请为函数和类型加上 `ege::`。按开发任务查找接口也可以使用 [API 速查](../api.md)。完整声明见 SDK 的 `include/ege.h`。

## 绘图与显示

- [绘图环境](env/index.md)　创建窗口、管理绘图页、设置视口和刷新画面
- [图形绘制](draw/index.md)　绘制点线、几何图形和路径，设置线型和填充
- [颜色](col/index.md)　合成颜色、分离通道和转换颜色空间
- [图像处理](img/index.md)　读写文件、操作像素、缩放、旋转与透明混合
- [文字输出](font/index.md)　设置字体、测量文本和控制对齐方式

## 交互与多媒体

- [键盘鼠标输入](input/index.md)　查询按键状态，读取键盘和鼠标消息
- [时间](time/index.md)　计时、延时与帧率控制
- [MUSIC](music/MUSIC.md)　打开音频文件，播放、暂停与定位
- [sys_edit](edit/sys_edit.md)　在 Windows 图形窗口中添加文本输入框
- [控制台](console/index.md)　创建和管理控制台窗口

## 工具与常量

- [数学](math/index.md)　三维向量与空间旋转
- [随机数](rand/index.md)　生成随机数和设置种子
- [预定义常量](macro/index.md)　版本号和编译期宏
- [其它](other/index.md)　窗口句柄、输入对话框和帧率查询

```{toctree}
:hidden:

env/index
draw/index
col/index
img/index
font/index
input/index
time/index
music/MUSIC
edit/sys_edit
console/index
math/index
rand/index
macro/index
other/index
```
