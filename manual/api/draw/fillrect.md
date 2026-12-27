# fillrect

:::{container} illustrated

绘制带边框的填充矩形。用 [setfillcolor](../col/setfillcolor.md) 设置内部颜色，用 [setcolor](../col/setcolor.md) 或 [setlinecolor](../col/setlinecolor.md) 设置边框颜色。

![rectangle 只画边框，fillrect 同时画边框并填充，solidrect 和 bar 只填充矩形](rect-styles.svg)

只画边框可用 [rectangle](rectangle.md)，只填充内部可用 [solidrect](solidrect.md)。

:::

## 函数签名

```cpp
void fillrect(int left, int top, int right, int bottom, PIMAGE pimg = NULL);
```

## 参数

- `left` 矩形左部 x 坐标。
- `top` 矩形上部 y 坐标。
- `right` 矩形右部 x 坐标（该点取不到，实际右边界为 right-1 ）。
- `bottom` 矩形下部 y 坐标（该点取不到，实际下边界为 bottom-1 ）。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
