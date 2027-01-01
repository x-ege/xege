# fillpoly_gradient

:::{container} illustrated

按顶点颜色渐变填充一组三角形。每个 [ege_colpoint](ege_colpoint.md) 都给出一个顶点的位置和颜色，三角形内部的颜色由三个顶点的颜色插值得到。

![四个带颜色的顶点构成两个三角形，顶点 1 和 2 之间的边为它们的公共边](classic-triangles.svg)

每三个连续顶点组成一个三角形。图中 `(0, 1, 2)` 与 `(1, 2, 3)` 共用顶点 1 和 2 之间的边。

:::

## 函数签名

```cpp
void fillpoly_gradient(int numOfPoints, const ege_colpoint* points, PIMAGE pimg = NULL);
```

## 参数

- `numOfPoints` 顶点个数，少于 3 时不绘制。
- `points` 指向 [ege_colpoint](ege_colpoint.md) 数组，每个元素包含坐标和颜色。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 示例代码

在已初始化的窗口中绘制一个三色渐变三角形。

```cpp
const ege_colpoint vertices[] = {
    {160, 20, RED}, {40, 180, GREEN}, {280, 180, BLUE}
};
fillpoly_gradient(3, vertices);
```
