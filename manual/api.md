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

```cpp
#include <graphics.h>

int main()
{
    initgraph(640, 480, INIT_DEFAULT);
    setcolor(RED);
    circle(320, 240, 100);
    rectangle(100, 100, 540, 380);
    getch();
    closegraph();
    return 0;
}
```

## 水平移动的圆

使用 `INIT_ANIMATION` 手动刷新。关闭窗口或按任意键退出。

```cpp
#include <graphics.h>

int main()
{
    initgraph(640, 480, INIT_ANIMATION);
    int x = 0;
    while (is_run() && !kbhit()) {
        cleardevice();
        circle(x, 240, 50);
        x = (x + 5) % 640;
        delay_fps(60);
    }
    closegraph();
    return 0;
}
```

更多完整程序见[入门教程](tutorial/index.md)。
