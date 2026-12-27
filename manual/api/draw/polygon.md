# polygon

:::{container} illustrated

依次连接各顶点并自动闭合，绘制多边形轮廓。内部不填充。

![相同的三个顶点，polyline 绘制折线，polygon 还会连接首尾](open-closed.svg)

对比 [polyline](polyline.md) 的效果。图中两次调用都使用示例代码里的三个顶点，只有底边不同。

:::

## 函数签名

```cpp
void polygon(int numOfPoints, const int* points, PIMAGE pimg = NULL);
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
    polygon(3, points);
    getch();
    closegraph();
    return 0;
}
```
