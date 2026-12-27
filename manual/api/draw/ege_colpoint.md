# ege_colpoint 结构体

:::{container} illustrated

保存一个顶点的坐标和颜色，用于 [fillpoly_gradient](fillpoly_gradient.md) 的渐变填充。

![三角形三个顶点各带一种颜色，内部颜色根据顶点颜色插值。](vector-vertex.svg)

图中 P0、P1、P2 分别给出黄色、蓝色和绿色。改变其中一个顶点的颜色，会影响三角形内部的渐变。

:::

## 类型定义

```cpp
struct ege_colpoint {
    float x;
    float y;
    color_t color;
};
```

## 成员

- `x`、`y` 顶点坐标。
- `color` 顶点的颜色。
