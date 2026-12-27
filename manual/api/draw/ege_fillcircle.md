# ege_fillcircle

:::{container} illustrated

填充圆的内部，不绘制边框。用 [setfillcolor](../col/setfillcolor.md) 设置填充颜色。

![左侧以 (x, y) 为圆心，半径为 r。右侧是相同大小的填充圆。](vector-circle.svg)

`(x, y)` 是圆心，`radius` 是半径。要给实心圆添加轮廓，再用相同的圆心和半径调用 [ege_circle](ege_circle.md)。

:::

## 函数签名

```cpp
void ege_fillcircle(
    float x,
    float y,
    float radius,
    PIMAGE pimg = NULL
);
```

## 注意事项

使用的是 ARGB 颜色，透明度不能为 0，否则可能无绘制效果。

## 参数

- `x` 圆的圆心 x 坐标。
- `y` 圆的圆心 y 坐标。
- `radius` 圆的半径。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 示例代码

[山间落日](ege_fillpoly.md#示例代码)先画一个实心圆，再用多边形遮住它的下半部。
