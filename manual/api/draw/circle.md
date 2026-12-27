# circle

:::{container} illustrated

以 `(x, y)` 为圆心、`radius` 为半径画圆周，保留圆内原有的图像。用 [setcolor](../col/setcolor.md) 或 [setlinecolor](../col/setlinecolor.md) 设置线条颜色。

![circle 只画圆周，fillcircle 画圆周并填充内部，solidcircle 只填充内部](circle-styles.svg)

需要填充时，选用带轮廓的 [fillcircle](fillcircle.md) 或无轮廓的 [solidcircle](solidcircle.md)。

:::

## 函数签名

```cpp
void circle(int x, int y, int radius, PIMAGE pimg = NULL);
void circlef(float x, float y, float radius, PIMAGE pimg = NULL);
```

## 参数

- `x` 圆的圆心 x 坐标。
- `y` 圆的圆心 y 坐标。
- `radius` 圆的半径。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
