# floodfillsurface

:::{container} illustrated

从 `(x, y)` 开始，只填充与起点相连且颜色等于 `areacolor` 的像素。图中指定的原色为白色，因此黄色部分会保留。

![从白色区域的标记点出发，按深色边框填充会覆盖黄色区域，按白色填充会保留黄色区域](classic-flood.svg)

用 [setfillcolor](setfillcolor.md) 设置纯色，或用 [setfillstyle](setfillstyle.md) 设置填充样式和颜色。按边界色填充时用 [floodfill](floodfill.md)。

:::

## 函数签名

```cpp
void floodfillsurface(
    int x,
    int y,
    color_t areacolor,
    PIMAGE pimg = NULL
);
```

## 参数

- `x` 填充的起始点 x 坐标。
- `y` 填充的起始点 y 坐标。
- `areacolor` 填充区域的原本颜色。等于该颜色且与起始点相连所构成的区域，由setfillcolor所设置的颜色来填充。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
