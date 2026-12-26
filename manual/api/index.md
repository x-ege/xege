# API 参考

包含 `<graphics.h>` 可直接调用接口。使用 `<ege.h>` 时，请为函数和类型加上 `ege::` 前缀。

## 绘图与显示

- [绘图环境](env/index.md)

  创建窗口、切换绘图页、设置视口和刷新画面。

  [initgraph](env/initgraph.md) [closegraph](env/closegraph.md) [settarget](env/settarget.md)

- [图形绘制](draw/index.md)

  绘制点、线、几何图形与路径，设置线型和填充。

  [line](draw/line.md) [circle](draw/circle.md) [rectangle](draw/rectangle.md)

- [颜色](col/index.md)

  合成颜色、提取通道分量，转换颜色空间。

  [EGERGB](col/EGERGB.md) [setcolor](col/setcolor.md) [setbkcolor](col/setbkcolor.md)

- [图像处理](img/index.md)

  读写图像文件、缩放、旋转和进行透明混合。

  [newimage](img/newimage.md) [getimage](img/getimage.md) [putimage](img/putimage.md)

- [文字输出](font/index.md)

  设置字体和对齐方式，测量并绘制文本。

  [setfont](font/setfont.md) [outtextxy](font/outtextxy.md) [xyprintf](font/xyprintf.md)

## 交互与多媒体

- [键盘鼠标](input/index.md)

  查询按键状态，读取键盘消息和鼠标位置。

  [getch](input/getch.md) [getkey](input/getkey.md) [getmouse](input/getmouse.md)

- [时间控制](time/index.md)

  控制动画帧率、延时和计时。

  [delay_fps](time/delay_fps.md) [delay_ms](time/delay_ms.md) [fclock](time/fclock.md)

- [音频播放](music/MUSIC.md)

  用 MUSIC 类打开音频文件，播放、暂停与定位。

  [OpenFile](music/MUSIC.md#打开与关闭) [Play](music/MUSIC.md#播放与定位) [GetLength](music/MUSIC.md#状态与返回值)

- [文本输入框](edit/sys_edit.md)

  用 sys_edit 在 Windows 图形窗口中接收文本。

  [create](edit/sys_edit.md#创建与销毁) [settext](edit/sys_edit.md#文本与样式) [destroy](edit/sys_edit.md#创建与销毁)

- [控制台](console/index.md)

  创建、显示和管理控制台窗口。

  [init_console](console/init_console.md) [show_console](console/show_console.md)

## 工具与常量

- [数学](math/index.md)

  使用三维向量进行空间旋转、点乘和叉乘。

  [VECTOR3D](math/index.md) [rotate_point3d_x](math/index.md)

- [随机数](rand/index.md)

  设置随机数种子，生成随机整数和浮点数。

  [random](rand/random.md) [randomf](rand/randomf.md) [randomize](rand/randomize.md)

- [预定义常量](macro/index.md)

  检查库版本号和编译期宏。

  [EGE_VERSION](macro/index.md) [EGE_VERSION_MAJOR](macro/index.md)

- [其它](other/index.md)

  获取窗口句柄、查询帧率和显示输入对话框。

  [getfps](other/getfps.md) [getHWnd](other/gethwnd.md) [getHDC](other/gethdc.md)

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
