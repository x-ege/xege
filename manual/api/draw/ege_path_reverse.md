# ege_path_reverse

:::{container} illustrated

反转路径中控制点的顺序。

![反转同一条开放折线后，原来的终点成为起点，线段位置不变。](vector-direction.svg)

图中折线的位置没有改变。反转前从 A 走向 B，反转后从 B 走向 A，此时 [ege_path_lastpoint](ege_path_lastpoint.md) 返回 A。

:::

## 函数签名

```cpp
void ege_path_reverse(
    ege_path* path           // 路径
);
```

## 参数

- `path` 路径的指针

## 返回值

无。
