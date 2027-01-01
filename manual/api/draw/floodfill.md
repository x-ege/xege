# floodfill

:::{container} illustrated

从 `(x, y)` 开始向相邻像素填充，遇到 `border` 指定的边界颜色时停止。图中深色边框封闭，框内的白色和黄色区域都会被填充。

![从白色区域的标记点出发，按深色边框填充会覆盖黄色区域，按白色填充会保留黄色区域](classic-flood.svg)

用 [setfillcolor](setfillcolor.md) 设置纯色，或用 [setfillstyle](setfillstyle.md) 设置填充样式和颜色。只想替换相连的同色区域时用 [floodfillsurface](floodfillsurface.md)。

:::

## 函数签名

```cpp
void floodfill(
    int x,
    int y,
    int border,
    PIMAGE pimg = NULL
);
```

## 参数

- `x` 填充的起始点 x 坐标。
- `y` 填充的起始点 y 坐标。
- `border` 填充的边界颜色。填充动作在该颜色围成的区域内填充。如果该颜色围成的区域不封闭，那么将使全屏幕都填充上。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
