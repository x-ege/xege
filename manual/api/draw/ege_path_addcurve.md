# ege_path_addcurve

:::{container} illustrated

向当前图形单元添加一段经过给定点的基数样条曲线。

![同一组点分别用开放、闭合和闭合填充样条绘制。曲线穿过每个给定点。](vector-spline.svg)

图中黑点是曲线经过的位置。开放曲线在末点停下，闭合曲线从末点弯回起点，填充则覆盖围成的区域。

:::

## 说明

如果路径中的当前图形单元没有闭合，会自动在当前图形单元的末尾点与新添加
图形的起始点之间用一条直线连接。
如果不希望自动连接，可以在添加前调用 [ege_path_start](ege_path_start.md) 开始新的图形单元

## 函数签名

```cpp
void ege_path_addcurve(
    ege_path* path,           // 路径
    int numOfPoints,          // 控制点个数
    const ege_point* points   // 控制点数组
);

void ege_path_addcurve(
    ege_path* path,           // 路径
    int numOfPoints,          // 控制点个数
    const ege_point* points,  // 控制点数组
    float tension             // 曲线张力
);
```

## 参数

- `path` 路径
- `numOfPoints` 控制点顶点个数，至少为 2
- `points` 控制点顶点数组
- `tension` 曲线张力，值为 0 时曲线变为直线

## 返回值

无。
