# ege_drawclosedcurve

:::{container} illustrated

绘制经过给定点的闭合基数样条曲线。用 [setcolor](../col/setcolor.md) 或 [setlinecolor](../col/setlinecolor.md) 设置线条颜色。

![同一组点分别用开放、闭合和闭合填充样条绘制。曲线穿过每个给定点。](vector-spline.svg)

图中黑点是曲线经过的位置。开放曲线在末点停下，闭合曲线从末点弯回起点，填充则覆盖围成的区域。

:::

## 函数签名

```cpp
void ege_drawclosedcurve(int numOfPoints, const ege_point* points, PIMAGE pimg = NULL);
void ege_drawclosedcurve(
    int numOfPoints, const ege_point* points, float tension, PIMAGE pimg = NULL);
```

## 注意事项

使用的是 ARGB 颜色，透明度不能为 0，否则无绘制效果。

## 参数

- `numOfPoints` 点的个数。
- `points` 每个点的坐标，数组元素个数为 numOfPoints。 基数样条曲线经过所有点。
- `tension` 曲线张力，为 0.0 时闭合曲线变为多边形。图中取 `tension = 0.5`。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
