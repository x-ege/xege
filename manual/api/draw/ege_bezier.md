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

- `numOfPoints` 控制多边形点的个数，数值需要是 3n+1 ，如果不是，则忽略最后面若干个点。
- `points` 每个点的坐标，数组元素个数为 numOfPoints。 每一条 bezier 曲线由两个端点和两个控制点组成，相邻两条则共用端点。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
