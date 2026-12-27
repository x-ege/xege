# arc

:::{container} illustrated

以 `(x, y)` 为圆心、`radius` 为半径画一段圆弧。角度从正右方起算，逆时针增大。起始角为 0°、终止角为 90° 时，画出右上方的四分之一圆弧。

![从正右方的 0° 到正上方的 90°，arc 画四分之一圆弧，pieslice 把弧和圆心连成填充扇形](classic-arc.svg)

用 [setcolor](../col/setcolor.md) 或 [setlinecolor](../col/setlinecolor.md) 设置弧线颜色。需要填充圆扇形时，改用 [pieslice](pieslice.md)。

:::

## 函数签名

```cpp
void arc(
    int x,
    int y,
    int stangle,
    int endangle,
    int radius,
    PIMAGE pimg = NULL
);
void arcf(
    float x,
    float y,
    float stangle,
    float endangle,
    float radius,
    PIMAGE pimg = NULL
);
```

## 参数

- `x` 圆弧的圆心 x 坐标。
- `y` 圆弧的圆心 y 坐标。
- `stangle` 圆弧的起始角的角度（一周是360°）。
- `endangle` 圆弧的终止角的角度（一周是360°）。
- `radius` 圆弧的半径。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
