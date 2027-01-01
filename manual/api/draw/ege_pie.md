# ege_pie

:::{container} illustrated

绘制扇形轮廓，用 [setcolor](../col/setcolor.md) 指定颜色。

![同样从右侧起顺时针扫过 90°，左边只描扇形边界，右边填满扇形。](vector-sector.svg)

弧的首尾各有一条直线连向椭圆中心。只需要弧线时用 [ege_arc](ege_arc.md)，需要填充时用 [ege_fillpie](ege_fillpie.md)。

:::

## 函数签名

```cpp
void ege_pie(
    float x,
    float y,
    float w,
    float h,
    float startAngle,
    float sweepAngle,
    PIMAGE pimg = NULL
);
```

## 注意事项

使用的是 ARGB 颜色，透明度不能为 0，否则无绘制效果。

## 参数

- `x` 包围椭圆的矩形的左上角x坐标。
- `y` 包围椭圆的矩形的左上角y坐标。
- `w` 包围椭圆的矩形的宽。
- `h` 包围椭圆的矩形的高。
- `startAngle` 扇形开始的角度（单位为角度，x正方向为0度，y正方向为90度）。
- `sweepAngle` 扇形扫过的角度。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
