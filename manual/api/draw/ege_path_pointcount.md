# ege_path_pointcount

:::{container} illustrated

获取路径上的控制点个数。

![一条折线依次经过三个点。每个点的坐标和类型在两个数组中使用相同的下标。](vector-nodes.svg)

图中的折线有两条线段、三个点，返回值为 3。一段三次贝塞尔曲线还会计入两个控制点。

:::

## 函数签名

```cpp
int ege_path_pointcount(
    const ege_path* path      // 路径
);
```

## 参数

- `path` 路径的指针

## 返回值

路径上的控制点个数。
