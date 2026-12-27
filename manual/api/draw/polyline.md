# polyline

:::{container} illustrated

依次连接相邻顶点绘制折线。最后一个顶点和第一个顶点之间不会自动连线。

![相同的三个顶点，polyline 绘制折线，polygon 还会连接首尾](open-closed.svg)

同样的三个顶点，用 [polygon](polygon.md) 会多画一条底边。[双色风筝](polygon.md#示例代码) 用折线画尾线，用多边形画闭合的外框。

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

:::{container} example-output

<img loading="lazy" width="720" height="450" src="../../_static/examples/trend.webp" alt="薄荷色底上，深绿色折线依次经过七个点，末端用橙色标出">

**七点折线图**
数组里每两个整数表示一个顶点。交换第 3 和第 4 对坐标，点的位置不变，经过它们的线段却改变了方向。

:::

[下载 trend.cpp](../../demo/trend.cpp)

```{literalinclude} ../../demo/trend.cpp
:language: cpp
```
