# ege_path_getbounds

:::{container} illustrated

获取能包围整条路径的矩形。

![虚线矩形包围整条曲线路径，左上角和宽高确定矩形位置和尺寸。](vector-bounds.svg)

图中虚线框表示包围矩形。带画笔信息的重载还要考虑线宽和连接样式，返回的范围可能大于路径本身。

:::

## 函数签名

```cpp
ege_rect ege_path_getbounds(
    const ege_path* path,                       // 路径
    const ege_transform_matrix* matrix = NULL   // 变换矩阵
);
ege_rect ege_path_getbounds(
    const ege_path* path,                       // 路径
    const ege_transform_matrix* matrix,         // 变换矩阵
    PCIMAGE pimg                                // 目标图像
);
```

## 参数

- `path` 路径的指针
- `matrix` 变换矩阵，计算边界前先对路径进行坐标变换，变换后再进行计算(变换仅用于此次计算，不更改源路径)。 如果为 NULL 则不进行变换。
- `pimg` 目标图像。 线条线宽和线条连接处样式等设置的不同会影响边界的大小。

## 返回值

路径的边界（矩形）。
