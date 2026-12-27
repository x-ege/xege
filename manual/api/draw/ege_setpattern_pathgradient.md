# ege_setpattern_pathgradient

:::{container} illustrated

将高级绘图的填充模式设为路径渐变。可以分别指定中心和多边形各顶点的颜色。

![四个顶点限定矩形渐变区域，颜色从黄色中心向四条蓝色边界过渡。](vector-gradient-area.svg)

图中四个顶点都用蓝色，中心为黄色。填充区域应在多边形内部，超出边界的效果无法保证。

:::

## 函数签名

```cpp
void ege_setpattern_pathgradient(
    ege_point center, color_t centerColor, int count, const ege_point* points,
    int colorCount, const color_t* pointColors, PIMAGE pimg = NULL);
```

## 参数

- `center，centerColor` 中心点的坐标及颜色
- `count，points` 围成区域的多边形的点的个数和坐标
- `colorCount,pointColors` 多边形每个点对应的颜色。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
