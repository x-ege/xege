# EGERGB

:::{container} illustrated

将红、绿、蓝三个分量合成一个 RGB 颜色值。每个分量取 0 到 255，数值越大，对应的颜色越强。

![红色分量为 255，绿色和蓝色为 0，画出红色圆环](../../tutorial/rgb-circle.svg)

例如，把 `EGERGB(255, 0, 0)` 传给 [setcolor](setcolor.md)，再用 [circle](../draw/circle.md) 就可以画出红色圆环。

:::

## 函数签名

```cpp
color_t EGERGB(
    BYTE red,        // 红色分量
    BYTE green,      // 绿色分量
    BYTE blue        // 蓝色分量
);
```

## 参数

- `red` 红色分量，取值范围：0 到 255。
- `green` 绿色分量，取值范围：0 到 255。
- `blue` 蓝色分量，取值范围：0 到 255。

## 返回值

合成的 RGB 颜色。
