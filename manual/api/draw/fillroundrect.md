# fillroundrect

:::{container} illustrated

画带边框的填充圆角矩形。用 [setcolor](../col/setcolor.md) 设置边框颜色，用 [setfillcolor](setfillcolor.md) 设置内部颜色。可以共用一个圆角半径，也可以分别设置水平和垂直半径。

![相同圆角设置下，三个矩形依次只描边、描边并填充、只填充](classic-roundrect.svg)

只画边框用 [roundrect](roundrect.md)，只填充内部用 [solidroundrect](solidroundrect.md)。

:::

## 函数签名

```cpp
void fillroundrect(
    int left, int top, int right, int bottom, int radius, PIMAGE pimg = NULL);
void fillroundrect(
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
fillroundrect(40, 40, 240, 160, 20, 12);
```
