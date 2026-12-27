# solidroundrect

:::{container} illustrated

用 [setfillcolor](setfillcolor.md) 选定的颜色填充圆角矩形，省去边框。可以给出一个圆角半径，也可以分别指定圆角的水平和垂直半径。

![相同圆角设置下，三个矩形依次只描边、描边并填充、只填充](classic-roundrect.svg)

需要描边时，选用带填充的 [fillroundrect](fillroundrect.md) 或只画轮廓的 [roundrect](roundrect.md)。

:::

## 函数签名

```cpp
void solidroundrect(
    int left, int top, int right, int bottom, int radius, PIMAGE pimg = NULL);
void solidroundrect(
    int left, int top, int right, int bottom, int xRadius, int yRadius,
    PIMAGE pimg = NULL);
```

## 参数

- `left` 矩形左部 x 坐标。
- `top` 矩形上部 y 坐标。
- `right` 矩形右部 x 坐标（该点取不到，实际右边界为right-1）。
- `bottom` 矩形下部 y 坐标（该点取不到，实际下边界为bottom-1）。
- `radius` 两个方向共用的圆角半径。
- `xRadius` 圆角的x方向半径
- `yRadius` 圆角的y方向半径
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 示例代码

:::{container} example-output

<img loading="lazy" width="720" height="450" src="../../_static/examples/pulse.webp" alt="九根高低不同的圆角竖条沿同一水平中线排列，中间最高的一根为橙色">

**圆角音柱**
每根音柱宽 40 像素，圆角半径取 20，两端就成了半圆。把最后一个参数换成 `6`，比较顶部和底部的轮廓。

:::

[下载 pulse.cpp](../../demo/pulse.cpp)

```{literalinclude} ../../demo/pulse.cpp
:language: cpp
```
