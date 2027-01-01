# ege_circle

:::{container} illustrated

绘制圆周，保留圆内原有图像。用 [setcolor](../col/setcolor.md) 或 [setlinecolor](../col/setlinecolor.md) 设置线条颜色。

![左侧以 (x, y) 为圆心，半径为 r。右侧是相同大小的填充圆。](vector-circle.svg)

`(x, y)` 是圆心，`radius` 是半径。只填充圆内部时，使用 [ege_fillcircle](ege_fillcircle.md)。

:::

## 函数签名

```cpp
void ege_circle(
    float x,
    float y,
    float radius,
    PIMAGE pimg = NULL
);
```

## 参数

- `x` 圆的圆心 x 坐标。
- `y` 圆的圆心 y 坐标。
- `radius` 圆的半径。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 示例代码

[环形进度条](ege_arc.md#示例代码)先画浅色整圆，再用相同半径的彩色圆弧表示进度。
