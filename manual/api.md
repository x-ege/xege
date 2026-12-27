# EGE API 速查

从 [API 参考](api/index.md) 进入完整分类。下表按开发任务列出常用入口，函数签名、重载和平台限制由各自的页面维护。

| 要做什么 | 相关接口 |
| --- | --- |
| 打开和管理窗口 | [initgraph](api/env/initgraph.md) · [setcaption](api/env/setcaption.md) · [is_run](api/env/is_run.md) · [closegraph](api/env/closegraph.md) |
| 切换绘图目标 | [settarget](api/env/settarget.md) · [gettarget](api/env/gettarget.md) · [cleardevice](api/env/cleardevice.md) |
| 绘制点线和形状 | [line](api/draw/line.md) · [circle](api/draw/circle.md) · [rectangle](api/draw/rectangle.md) · [polygon](api/draw/polygon.md) |
| 设置颜色 | [颜色表示](api/col/intro.md) · [setlinecolor](api/col/setlinecolor.md) · [setfillcolor](api/col/setfillcolor.md) |
| 输出文字 | [setfont](api/font/setfont.md) · [outtextxy](api/font/outtextxy.md) · [xyprintf](api/font/xyprintf.md) |
| 读写图像 | [newimage](api/img/newimage.md) · [getimage](api/img/getimage.md) · [saveimage](api/img/saveimage.md) · [delimage](api/img/delimage.md) |
| 粘贴和变换图像 | [putimage](api/img/putimage.md) · [putimage_alphablend](api/img/putimage_alphablend.md) · [putimage_rotatezoom](api/img/putimage_rotatezoom.md) |
| 处理输入 | [getch](api/input/getch.md) · [getkey](api/input/getkey.md) · [getmouse](api/input/getmouse.md) · [sys_edit](api/edit/sys_edit.md) |
| 控制帧率和声音 | [delay_fps](api/time/delay_fps.md) · [getfps](api/other/getfps.md) · [MUSIC](api/music/MUSIC.md) |

## 基础绘图

:::{container} example-output

<img loading="lazy" width="720" height="450" src="_static/examples/frame.webp" alt="浅青色画布上，深蓝色矩形、橙色圆环和一个小圆点组成相机图标">

**用三个图形画相机**
先用 [rectangle](api/draw/rectangle.md) 画机身，再用 [circle](api/draw/circle.md) 画镜头。两个轮廓的线宽都由 [setlinewidth](api/draw/setlinewidth.md) 控制，右上角的实心圆只用填充色。

:::

[下载 frame.cpp](api/frame.cpp)

```{literalinclude} api/frame.cpp
:language: cpp
```

## 水平移动的圆

:::{container} example-output

<video controls muted playsinline preload="none" aria-label="蓝色圆环向右移动，圆心越过右边界后从左侧继续移动" poster="_static/examples/moving.webp" src="_static/examples/moving.mp4"></video>

**每帧向右移动 5 像素**
用 `INIT_ANIMATION` 手动刷新。每帧先[清空画布](api/env/cleardevice.md)，再画圆并更新圆心。横坐标达到 720 时回到 0。关闭窗口或按任意键退出。

:::

[下载 moving.cpp](api/moving.cpp)

```{literalinclude} api/moving.cpp
:language: cpp
```

更多完整程序见[示例程序](demo/index.md)和[入门教程](tutorial/index.md)。
