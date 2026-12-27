# ege_path_warp

:::{container} illustrated

将矩形中的路径映射到目标四边形。

![矩形四角映射到四边形的四个顶点，内部的线条随之变形。](vector-warp.svg)

按左上、右上、左下、右下的顺序传入四个目标点。图中数字是数组下标，两条对角线的交点随变换向左移动。

:::

## 说明

透视变换会将路径中的曲线平展为一系列直线段。源矩形的四角与目标顶点按下表对应。

| 矩形顶点 | 四边形顶点 |
| --- | --- |
| 左上角 | [0] |
| 右上角 | [1] |
| 左下角 | [2] |
| 右下角 | [3] |

## 函数签名

```cpp
void ege_path_warp(
    ege_path* path,                             // 路径
    const ege_point* points,                    // 四边形的顶点
    int count,                                  // 顶点个数
    const ege_rect* rect,                       // 路径中的矩形区域
    const ege_transform_matrix* matrix = NULL   // 变换矩阵
);
void ege_path_warp(
    ege_path* path,                             // 路径
    const ege_point* points,                    // 四边形的顶点
    int count,                                  // 顶点个数
    const ege_rect* rect,                       // 路径中的矩形区域
    const ege_transform_matrix* matrix,         // 变换矩阵
    float flatness                              // 平整度
);
```

## 参数

- `path` 路径的指针
- `points` 存储四边形的4个顶点的坐标，如果是平行四边形，则可只存储3个。
- `count` 存储的四边形的顶点的数量，4个任意四边形，3个则为平行四边形。
- `rect` 路径中的矩形区域。
- `matrix` 变换矩阵，指定要对路径上的控制点进行的变换。 如果为 NULL 则不进行变换。
- `flatness` 平整度。指定路径与其平展近似值之间的最大误差。 减少平整度会增加近似值中的线段数。

## 返回值

无。
