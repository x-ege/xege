# fillcircle

:::{container} illustrated

绘制带轮廓的实心圆。用 [setfillcolor](../col/setfillcolor.md) 设置内部颜色，再用 [setcolor](../col/setcolor.md) 或 [setlinecolor](../col/setlinecolor.md) 设置圆周颜色。

![circle 只画圆周，fillcircle 画圆周并填充内部，solidcircle 只填充内部](circle-styles.svg)

只画圆周可用 [circle](circle.md)，只填充内部可用 [solidcircle](solidcircle.md)。

:::

## 函数签名

```cpp
void fillcircle(int x, int y, int radius, PIMAGE pimg = NULL);
void fillcirclef(float x, float y, float radius, PIMAGE pimg = NULL);
```

## 参数

- `x` 圆的圆心 x 坐标。
- `y` 圆的圆心 y 坐标。
- `radius` 圆的半径。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
