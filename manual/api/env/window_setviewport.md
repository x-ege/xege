# window_setviewport

:::{container} illustrated

设置窗口的可见范围。图中传入 `(100, 100, 400, 400)`，记录的宽和高各为 300 像素。用 [window_getviewport](window_getviewport.md) 可以读回这四个边界值。

![以 640 × 480 的绘图页为例，记录的窗口范围从 (100, 100) 到右下边界 (400, 400)，宽高均为 300](env-bounds.svg)

当前实现仍从显示页的左上角刷新窗口，不能靠改变这组坐标平移画面。要移动绘图原点并裁剪图形，用 [setviewport](setviewport.md)。

:::

## 函数签名

```cpp
void window_setviewport(
    int left,
    int top,
    int right,
    int bottom
);
```

## 参数

- `left`、`top` 窗口范围左上角的横、纵坐标。
- `right`、`bottom` 窗口范围的右边界和下边界，不包含在范围内。右下角的像素坐标为 `(right - 1, bottom - 1)`。

## 返回值

无。

## 示例代码

```cpp
#include <graphics.h>

int main()
{
    initgraph(640, 480, INIT_DEFAULT);
    setbkcolor(EGERGB(235, 243, 255));
    cleardevice();
    setcolor(EGERGB(37, 99, 185));
    setlinewidth(6);
    window_setviewport(100, 100, 400, 400);
    rectangle(0, 0, 200, 200);
    getch();
    closegraph();
    return 0;
}
```
