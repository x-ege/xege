# ege_path_transform

:::{container} illustrated

把指定的变换矩阵应用到路径的控制点上。

![点 P 从 (30, 20) 移到 (90, 50)，向右 60，向下 30。](vector-translate.svg)

若矩阵只表示平移 `(60, 30)`，路径中的点 `(30, 20)` 会变为 `(90, 50)`。这里改变的是路径数据。

:::

## 函数签名

```cpp
void ege_path_transform(
    ege_path* path,                          // 路径
    const ege_transform_matrix* matrix       // 变换矩阵
);
```

## 参数

- `path` 路径的指针
- `matrix` 变换矩阵。

## 返回值

无。
