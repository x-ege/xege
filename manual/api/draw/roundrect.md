# roundrect

:::{container} illustrated

用两个对角点确定矩形范围，只绘制圆角边框。用 [setcolor](../col/setcolor.md) 设置边框颜色。传入一个 `radius` 时，四个角都采用相同的圆弧。

![相同圆角设置下，三个矩形依次只描边、描边并填充、只填充](classic-roundrect.svg)

分别设置 `xRadius` 和 `yRadius` 可让圆角呈椭圆弧。需要填充时用 [fillroundrect](fillroundrect.md)。

:::

## 函数签名

```cpp
void roundrect(int left, int top, int right, int bottom, int radius, PIMAGE pimg = NULL);
void roundrect(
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

```cpp
roundrect(40, 40, 240, 160, 20, 12);
```
