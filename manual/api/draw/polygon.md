# polygon

:::{container} illustrated

依次连接各顶点并自动闭合，绘制多边形轮廓。内部不填充。

![相同的三个顶点，polyline 绘制折线，polygon 还会连接首尾](open-closed.svg)

对比 [polyline](polyline.md) 的效果。图中两次调用都使用相同的三个顶点，只有底边不同。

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

:::{container} example-output

<img loading="lazy" width="720" height="450" src="../../_static/examples/kite.webp" alt="黄红两色的四边形风筝，尾线从下角向左延伸">

**双色风筝**
用 [polyline](polyline.md) 画尾线，用 `polygon` 画闭合的外框。把 `polygon(4, rim)` 改为 `polyline(4, rim)`，看看风筝会少哪一条边。

:::

[下载 kite.cpp](../../demo/kite.cpp)

```{literalinclude} ../../demo/kite.cpp
:language: cpp
```
