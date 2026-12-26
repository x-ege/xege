# ege_setpattern_ellipsegradient

设置高级函数颜色填充模式为椭圆渐变颜色填充模式。
有效区域为椭圆区域，区域内容颜色渐变填充。
填充区域在有效区域内才能正确填充。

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
