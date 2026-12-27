# solidcircle

:::{container} illustrated

以 `(x, y)` 为圆心绘制无边框的实心圆，填充颜色由 [setfillcolor](../col/setfillcolor.md) 指定。改变线条颜色不会给圆添加轮廓。

![circle 只画圆周，fillcircle 画圆周并填充内部，solidcircle 只填充内部](circle-styles.svg)

需要同时画出圆周时，使用 [fillcircle](fillcircle.md)。

:::

## 函数签名

```cpp
void solidcircle(int x, int y, int radius, PIMAGE pimg = NULL);
void solidcirclef(float x, float y, float radius, PIMAGE pimg = NULL);
```

## 参数

- `x` 圆的圆心 x 坐标。
- `y` 圆的圆心 y 坐标。
- `radius` 圆的半径。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 示例

在 320 × 200 的窗口中，`solidcircle(160, 100, 64)` 会在窗口中央画一个半径为 64 像素的圆。完整程序见[快速开始](../../intro/index.md)。

![圆心距窗口左边 160 像素、上边 100 像素，半径为 64 像素](../../intro/coordinates.svg)

## 示例代码

[行星轨道](circle.md#示例代码)用细线画出三道圆形轨道，再用不同大小的实心圆画出行星。
