# ege_path_addpolygon

:::{container} illustrated

往路径中添加一个多边形。

![左侧为三点折线，右侧绿色线段表示自动连接 C 和 A 的闭合边。](vector-poly.svg)

只需给出 A、B、C 三个顶点，最后一个顶点会连回起点。想保留开口时使用 [ege_path_addpolyline](ege_path_addpolyline.md)。

:::

## 说明

添加的图形为闭合图形，相当于开始一个新的图形单元然后添加图形并将其闭合。
不会自动与上一个图形单元进行连接，也不会闭合上一个图形单元。

## 函数签名

```cpp
void ege_path_addpolygon(
    ege_path* path,           // 路径
    int numOfPoints,          // 多边形顶点个数
    const ege_point* points   // 多边形顶点数组
);
```

## 参数

- `path` 路径
- `numOfPoints` 多边形顶点个数，至少为 3
- `points` 多边形顶点数组

## 返回值

无。
