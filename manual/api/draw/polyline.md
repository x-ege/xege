# polyline

:::{container} illustrated

依次连接相邻顶点绘制折线。最后一个顶点和第一个顶点之间不会自动连线。

![相同的三个顶点，polyline 绘制折线，polygon 还会连接首尾](open-closed.svg)

对比 [polygon](polygon.md) 的效果。图中两次调用都使用示例代码里的三个顶点，只有底边不同。

:::

## 函数签名

```cpp
void polyline(int numOfPoints, const int* points, PIMAGE pimg = NULL);
```

## 参数

- `numOfPoints` 顶点个数。
- `points` 坐标数组，按 `x0, y0, x1, y1, ...` 排列，共 `2 * numOfPoints` 个整数。
- `pimg` 目标图像，默认使用当前绘图目标。

## 返回值

无。

## 示例代码

```cpp
#include <graphics.h>

int main()
{
    initgraph(320, 200, INIT_DEFAULT);
    const int points[] = {40, 160, 160, 40, 280, 160};
    polyline(3, points);
    getch();
    closegraph();
    return 0;
}
```
