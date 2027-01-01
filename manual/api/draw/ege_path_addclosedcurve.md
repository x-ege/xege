# ege_path_addclosedcurve

:::{container} illustrated

向路径添加一条经过给定点的闭合基数样条曲线。

![同一组点分别用开放、闭合和闭合填充样条绘制。曲线穿过每个给定点。](vector-spline.svg)

图中黑点是曲线经过的位置。开放曲线在末点停下，闭合曲线从末点弯回起点，填充则覆盖围成的区域。

:::

## 说明

添加的图形为闭合图形，相当于开始一个新的图形单元然后添加图形并将其闭合。
不会自动与上一个图形单元进行连接，也不会闭合上一个图形单元。

## 函数签名

```cpp
void ege_path_addclosedcurve(
    ege_path* path,           // 路径
    int numOfPoints,          // 控制点个数
    const ege_point* points   // 控制点数组
);

void ege_path_addclosedcurve(
    ege_path* path,           // 路径
    int numOfPoints,          // 控制点个数
    const ege_point* points,  // 控制点数组
    float tension             // 曲线张力
);
```

## 参数

- `path` 路径
- `numOfPoints` 控制点顶点个数，至少为 3
- `points` 控制点顶点数组
- `tension` 曲线张力，值为 0 时曲线变为直线

## 返回值

无。
