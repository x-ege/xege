# ege_fillroundrect

:::{container} illustrated

填充圆角矩形，不绘制边框。用 [setfillcolor](../col/setfillcolor.md) 设置填充颜色。

![圆角半径从左上角开始沿顺时针编号，依次对应左上、右上、右下、左下。](vector-corners.svg)

一个半径让四个角一样圆。传入四个半径时，从左上角开始按顺时针顺序设置，某个半径为 0 时该角保留直角。

:::

## 函数签名

```cpp
void ege_fillroundrect(
    float x,
    float y,
    float w,
    float h,
    float radius,      // 圆角半径
    PIMAGE pimg = NULL
);
void ege_fillroundrect(
    float x,
    float y,
    float w,
    float h,
    float radius1,     // 左上角圆角半径
    float radius2,     // 右上角圆角半径
    float radius3,     // 右下角圆角半径
    float radius4,     // 左下角圆角半径
    PIMAGE pimg = NULL
);
```

## 注意事项

使用的是 ARGB 颜色，透明度不能为 0，否则无绘制效果。

## 参数

- `x` 矩形左上角 x 坐标。
- `y` 矩形左上角 y 坐标。
- `w` 矩形宽。
- `h` 矩形高。
- `radius` 四个圆角的半径（四个圆角都为同样的半径，因此半径最大为矩形最短边长的一半）
- `radius1, radius2, radius3, radius4` 从左上角开始按顺时针顺序对应的四个圆角的半径。 圆角半径最小为 0，无法大于矩形边长，如果相邻两个圆角的半径之和大于边长，则顺序靠前的优先。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 示例代码

[旋转的花瓣](ege_transform_rotate.md#示例代码)把矩形宽度设为 46、半径设为 23，让每片花瓣的两端呈半圆形。
