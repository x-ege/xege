# solidrect

:::{container} illustrated

按四条边的位置填充矩形，不绘制边框。用 [setfillcolor](../col/setfillcolor.md) 设置填充颜色。矩形宽度为 `right - left`，高度为 `bottom - top`。

![rectangle 只画边框，fillrect 同时画边框并填充，solidrect 和 bar 只填充矩形](rect-styles.svg)

[bar](bar.md) 也能绘制无边框矩形。需要边框时用 [fillrect](fillrect.md)。

:::

## 函数签名

```cpp
void solidrect(int left, int top, int right, int bottom, PIMAGE pimg = NULL);
```

## 参数

- `left` 矩形左部 x 坐标。
- `top` 矩形上部 y 坐标。
- `right` 矩形右部 x 坐标（该点取不到，实际右边界为 right-1 ）。
- `bottom` 矩形下部 y 坐标（该点取不到，实际下边界为 bottom-1 ）。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
