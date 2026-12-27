# fillpoly

:::{container} illustrated

依次连接各顶点，自动连接首尾，填充多边形并描边。用 [setcolor](../col/setcolor.md) 或 [setlinecolor](../col/setlinecolor.md) 设置轮廓颜色，用 [setfillcolor](setfillcolor.md) 设置内部颜色。

![五个顶点依次相连并封闭，fillpoly 在填充区域外描边，solidpoly 只填充](classic-poly.svg)

图中的五边形只需传入五个顶点。只填充内部时用 [solidpoly](solidpoly.md)。

:::

## 函数签名

```cpp
void fillpoly(
    int numOfPoints,
    const int *points,
    PIMAGE pimg = NULL
);
```

## 参数

- `numOfPoints` 多边形点的个数。
- `points` 每个点的坐标，数组元素个数为 `numOfPoints * 2`。 该函数会自动连接多边形首尾。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 示例代码

:::{container} example-output

<img loading="lazy" width="720" height="450" src="../../_static/examples/fish.webp" alt="薄荷色背景上，一条珊瑚红的小鱼面向右方，鱼尾是黄色三角形">

**纸片小鱼**
三组顶点分别描述鱼尾、鱼身和鱼鳍。每次只换填充色，保持深蓝色轮廓。把画鱼鳍的 `fillpoly` 换成 [solidpoly](solidpoly.md)，鱼鳍的边框就会消失。

:::

[下载 fish.cpp](../../demo/fish.cpp)

```{literalinclude} ../../demo/fish.cpp
:language: cpp
```

## 自交多边形


下列示例展示自交多边形的填充。插图来自旧版 Windows 手册，其他绘图后端的自交填充规则和边缘像素可能不同。

```cpp
#include <graphics.h>
int main()
{
    initgraph(600, 400);
    setfillcolor(RED);
    int pt[] = {
        0,   0,
        100, 0,
        100, 100,
        10,  10,
        90,  10,
        0,   100,
    };
    fillpoly(6, pt);
    getch();
    return 0;
}
```

![第一组顶点按旧版 Windows 的自交规则填充](fillpoly1.gif)

下面的第二组顶点包含部分重合的边。

```cpp
#include <graphics.h>

int main()
{
    initgraph(600, 400);
    setfillcolor(RED);
    int pt[] = {
        0,   0,
        100, 0,
        100, 100,
        0,   100,
        0,   0,
        100, 0,
        100, 120,
        0,   100,
    };
    fillpoly(8, pt);
    getch();
    return 0;
}
```

![第二组顶点在重叠区域留下空隙](fillpoly2.gif)
