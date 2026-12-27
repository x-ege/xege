# drawlines

:::{container} illustrated

每两个点组成一条独立的线段。按 `x1, y1, x2, y2` 的顺序存放每条线段的坐标。图中有四个点，传入的线段数为 `2`。

![同一组四个点，drawlines 分别连接 0 和 1、2 和 3，drawpoly 还连接 1 和 2](classic-segments.svg)

用 [setcolor](../col/setcolor.md) 或 [setlinecolor](../col/setlinecolor.md) 设置线条颜色。要把相邻点依次连起来，用 [drawpoly](drawpoly.md)。

:::

## 函数签名

```cpp
void drawlines(
    int numOfLines,
    const int *points,
    PIMAGE pimg = NULL
);
```

## 参数

- `numOfLines` 线段数目。
- `points` 每个点的坐标（每连续两个值依次为点的 x 坐标和 y 坐标）, 数组元素个数为 `numOfLines * 4`。 每两个点画一线段。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
