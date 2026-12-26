# fillpoly_gradient

按顶点颜色渐变填充一组三角形。每三个连续的顶点组成一个三角形，例如前四个顶点生成 `(0, 1, 2)` 和 `(1, 2, 3)` 两个三角形。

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
