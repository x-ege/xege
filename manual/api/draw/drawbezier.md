# drawbezier

:::{container} illustrated

绘制三次贝塞尔曲线。第一段使用四个点，曲线从 P0 出发，在 P3 结束。P1 和 P2 控制两端的切线方向。

![P0 和 P3 是曲线端点，分别通过虚线连接控制点 P1 和 P2](bezier-points.svg)

相邻两段共用一个端点，因此每增加一段只需再给出三个点。用 [setlinecolor](../col/setlinecolor.md) 设置线条颜色。

:::

## 函数签名

```cpp
void drawbezier(int numOfPoints, const int *points, PIMAGE pimg = NULL);
```

## 参数

- `numOfPoints` 端点和控制点的总数。绘制 n 段三次贝塞尔曲线需 `3 * n + 1` 个点。末尾不足一段的点会被忽略。
- `points` 每个点的坐标（每连续两个值依次为点的 x 坐标和 y 坐标），数组元素个数为 `numOfPoints * 2`。 每一条 bezier 曲线由两个端点和两个控制点组成，相邻两条则共用端点。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
