# ege_path_lastpoint

:::{container} illustrated

获取路径中最后一个图形单元的终点。

![一条折线依次经过三个点。每个点的坐标和类型在两个数组中使用相同的下标。](vector-nodes.svg)

图中从 P0 开始，经过 P1，最后到达 P2。此时返回的是 P2 的坐标。

:::

## 函数签名

```cpp
ege_point ege_path_lastpoint(
    const ege_path* path      // 路径
);
```

## 参数

- `path` 路径的指针

## 返回值

路径中最后一个图形单元的终点
