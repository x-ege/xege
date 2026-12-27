# 正弦曲线与三维波纹

:::{container} illustrated

蓝线是正弦曲线 `y = A sin(x)`，红线是抛物线 `y = x²/3 − 2.5`。改变振幅 A，观察两条曲线的交点怎样移动。

![蓝色正弦曲线穿过原点，在左右两侧与红色抛物线相交](../_static/examples/functions.webp)

**试一试**　按 ↑ 或 ↓ 把振幅增减 0.1，按空格键切换曲线和曲面。两种视图共用振幅。按 Esc 退出。

:::

## 示例代码

[下载 functions.cpp](functions.cpp)

```{literalinclude} functions.cpp
:language: cpp
```

## 运行与调整

:::{container} illustrated

按[安装与配置](../setup/index.md)编译运行。按空格键切到曲面，红点标出中心高度。将振幅从 2.0 降到 0，波纹会逐渐变平。

![振幅为 2.0 的三维波纹，蓝色网格从红点标记的波峰向外起伏](../_static/examples/functions-surface.webp)

**观察中心**　令 `r = √(x² + y²)`，高度为 `A sin(r) / r`。在中心直接取极限值 A，避免除以零。

:::

- `drawCurves` 每隔两个像素取一个点。窗口的 y 轴向下，所以数学坐标中的高度要从原点的纵坐标中减去。
- `project` 将空间中的点投影到窗口。用 [ege_fillpoly](../api/draw/ege_fillpoly.md) 从远到近填充相邻两行之间的区域，再画网格线，近处的波峰就会遮住后面的线。
