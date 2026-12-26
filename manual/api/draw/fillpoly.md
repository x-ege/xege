# fillpoly

绘制填充的多边形。
线条颜色由 setcolor() 函数或 setlinecolor() 函数指定，填充颜色由 setfillcolor() 函数指定。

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

运行结果：

![fillpoly 示意图](fillpoly1.gif)

第二个例子：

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

运行结果：

![fillpoly 示意图](fillpoly2.gif)
