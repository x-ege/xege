# ege_path_flatten

:::{container} illustrated

平展路径，将路径上的曲线转换为近似的直线段。

![同一段曲线用少量和较多的直线段近似，右侧折线更贴近曲线。](vector-flatten.svg)

虚线是原始曲线。减小 `flatness` 可以缩小允许的误差，通常也会增加折线的段数。

:::

## 函数签名

```cpp
void ege_path_flatten(
    ege_path* path,                             // 路径
    const ege_transform_matrix* matrix = NULL   // 变换矩阵
);
void ege_path_flatten(
    ege_path* path,                             // 路径
    const ege_transform_matrix* matrix,         // 变换矩阵
    float flatness                              // 平整度
);
```

## 参数

- `path` 路径的指针
- `matrix` 变换矩阵，指定要对路径上的控制点进行的变换。 如果为 NULL 则不进行变换。
- `flatness` 平整度。指定路径与其平展近似值之间的最大误差。 减少平整度会增加近似值中的线段数。

## 返回值

无。
