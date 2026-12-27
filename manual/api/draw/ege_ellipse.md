# ege_ellipse

:::{container} illustrated

绘制椭圆轮廓。用 [setcolor](../col/setcolor.md) 或 [setlinecolor](../col/setlinecolor.md) 设置线条颜色。

![椭圆与外接矩形的四条边相切，宽和高分别为 w 和 h。](vector-ellipse.svg)

`(x, y)` 是外接矩形的左上角。椭圆中心位于矩形中心，水平、竖直半径分别为宽度和高度的一半。

:::

## 函数签名

```cpp
void ege_ellipse(
    float x,
    float y,
    float w,
    float h,
    PIMAGE pimg = NULL
);
```

## 参数

- `x, y` 外接矩形左上角的坐标。
- `w, h` 外接矩形的宽和高。
- `pimg` 目标图像，默认为当前绘图目标。

## 返回值

无。

## 注意事项

请设置非零的 Alpha 分量，否则椭圆完全透明。
