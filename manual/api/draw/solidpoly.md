# solidpoly

:::{container} illustrated

按顶点顺序填充多边形，省去轮廓线。用 [setfillcolor](setfillcolor.md) 选择填充颜色，再把各顶点的 `x`、`y` 坐标依次写入数组。

![五个顶点依次相连并封闭，fillpoly 在填充区域外描边，solidpoly 只填充](classic-poly.svg)

图中五边形的末点和首点会自动相连。要同时绘制边框，用 [fillpoly](fillpoly.md)。

:::

## 函数签名

```cpp
void solidpoly(
    int numOfPoints,
    const int *points,
    PIMAGE pimg = NULL
);
```

## 参数

- `numOfPoints` 多边形点的个数。
- `points` 每个点的坐标，数组元素个数为 `numOfPoints * 2`。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 示例代码

[双色风筝](polygon.md#示例代码)先画两个无描边的三角形，最后统一画外框和骨架。
