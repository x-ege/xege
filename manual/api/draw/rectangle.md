# rectangle

:::{container} illustrated

按左、上、右、下四条边的位置绘制空心矩形，保留内部原有的图像。可用 [setlinecolor](../col/setlinecolor.md) 设置边框颜色。

![rectangle 只画边框，fillrect 同时画边框并填充，solidrect 和 bar 只填充矩形](rect-styles.svg)

需要填充时，选用带边框的 [fillrect](fillrect.md) 或无边框的 [solidrect](solidrect.md)。

:::

## 函数签名

```cpp
void rectangle(int left, int top, int right, int bottom, PIMAGE pimg = NULL);
```

## 参数

- `left` 矩形左部 x 坐标。
- `top` 矩形上部 y 坐标。
- `right` 矩形右部 x 坐标。
- `bottom` 矩形下部 y 坐标。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
