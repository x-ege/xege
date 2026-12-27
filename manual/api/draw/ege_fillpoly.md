# ege_fillpoly

:::{container} illustrated

填充多边形，不绘制边框。用 [setfillcolor](../col/setfillcolor.md) 设置填充颜色。

![左侧为三点折线，右侧绿色线段表示自动连接 C 和 A 的闭合边。](vector-poly.svg)

给出 A、B、C 三个顶点就能填充三角形。图中绿色线段标出闭合位置，若要绘制边框，还需单独描边。

:::

## 函数签名

```cpp
void ege_fillpoly(
    int numpoints,
    const ege_point* polypoints,
    PIMAGE pimg = NULL
);
```

## 注意事项

使用的是 ARGB 颜色，透明度不能为 0，否则无绘制效果。

## 参数

- `numpoints` 多边形顶点个数。
- `polypoints` 每个顶点的坐标，数组元素个数为 numpoints，首尾两个点自动相连。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
