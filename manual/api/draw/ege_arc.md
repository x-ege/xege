# ege_arc

:::{container} illustrated

绘制外接矩形内的一段椭圆弧。用 [setcolor](../col/setcolor.md) 或 [setlinecolor](../col/setlinecolor.md) 设置线条颜色。

![从椭圆最右端的 0° 开始，顺时针扫过 90°，到达椭圆下端。](vector-arc.svg)

`startAngle` 以正右方为 0°，`sweepAngle` 表示扫过的角度。图中从 0° 开始，顺时针扫过 90°。

:::

## 函数签名

```cpp
void ege_arc(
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
- `startAngle` 椭圆弧开始的角度（单位为角度，x正方向为0度，y正方向为90度）。
- `sweepAngle` 椭圆弧扫过的角度。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 示例代码

:::{container} example-output

<img loading="lazy" width="720" height="450" src="../../_static/examples/rings.webp" alt="三条同心圆弧分别显示 84%、62% 和 38% 的进度">

**环形进度条**
把起始角设为 `-90`，从正上方顺时针画弧。将第二个进度值改为 `0.5f`，绿色圆弧就会在正下方结束。

:::

[下载 rings.cpp](../../demo/rings.cpp)

```{literalinclude} ../../demo/rings.cpp
:language: cpp
```
