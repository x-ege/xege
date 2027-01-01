# drawpoly

:::{container} illustrated

按数组顺序把相邻的点连成折线。图中四个点连成三条线段。要画封闭多边形，在数组末尾再放一次首点坐标，并把这个点计入总数。

![同一组四个点，drawlines 分别连接 0 和 1、2 和 3，drawpoly 还连接 1 和 2](classic-segments.svg)

用 [setcolor](../col/setcolor.md) 或 [setlinecolor](../col/setlinecolor.md) 设置线条颜色。要分组画独立线段，用 [drawlines](drawlines.md)。

:::

## 函数签名

```cpp
void drawpoly(
    int numOfPoints,
    const int *points,
    PIMAGE pimg = NULL
);
```

## 参数

- `numOfPoints` 多边形点的个数。
- `points` 每个点的坐标（依次两个分别为x,y），数组元素个数为 `numOfPoints * 2`。 该函数并不会自动连接多边形首尾。如果需要画封闭的多边形，请将最后一个点设置为与第一点相同。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
