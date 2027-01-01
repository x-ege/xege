# ege_setpattern_ellipsegradient

:::{container} illustrated

将高级绘图的填充模式设为椭圆渐变。`x, y, w, h` 指定椭圆的外接矩形。

![椭圆中心为黄色，向外逐渐过渡到蓝色边界，虚线框表示椭圆的位置与大小。](vector-radial.svg)

图中中心点与椭圆中心重合，颜色从黄色逐渐过渡到蓝色。填充区域应保持在椭圆内。

:::

## 函数签名

```cpp
void ege_setpattern_ellipsegradient(
    ege_point center, color_t centerColor, float x, float y, float w, float h,
    color_t color, PIMAGE pimg = NULL);
```

## 参数

- `center，centerColor` 中心点的坐标及颜色
- `x, y, w, h` 包围椭圆的矩形的左上角坐标及宽高。
- `color` 椭圆边界颜色。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
