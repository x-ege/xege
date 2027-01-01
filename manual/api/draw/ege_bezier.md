# ege_bezier

:::{container} illustrated

绘制三次贝塞尔曲线。用 [setcolor](../col/setcolor.md) 或 [setlinecolor](../col/setlinecolor.md) 设置线条颜色。

![端点 P0、P3 位于曲线上，控制点 P1、P2 决定曲线在两端的方向。](bezier-points.svg)

从 P0 出发，沿 P0 到 P1 的方向起笔，沿 P2 到 P3 的方向收笔。曲线不一定经过两个控制点。

:::

## 函数签名

```cpp
void ege_bezier(int numOfPoints, const ege_point* points, PIMAGE pimg = NULL);
```

## 注意事项

使用的是 ARGB 颜色，透明度不能为 0，否则无绘制效果。

## 参数

- `numOfPoints` 数组中的点数。绘制 `n` 段曲线需要 `3 * n + 1` 个点，至少 4 个。
- `points` 按起点、两个控制点和终点排列的坐标数组。下一段沿用上一段的终点，再给出两个控制点和一个终点。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 示例代码

:::{container} example-output

<img loading="lazy" width="720" height="450" src="../../_static/examples/waves.webp" alt="浅绿色底上三条平行的波浪线，从上至下依次为青绿、蓝色和深蓝色">

**连续的波纹**
每行用 7 个点画两段曲线。第 4 个点是接缝，前后两个控制点关于它对称。把所有 `172` 改成 `86`，比较波浪的高度。

:::

[下载 waves.cpp](../../demo/waves.cpp)

```{literalinclude} ../../demo/waves.cpp
:language: cpp
```
