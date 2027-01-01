# EGEARGB

:::{container} illustrated

按 Alpha、红、绿、蓝的顺序传入四个分量，合成 ARGB 颜色。

![0x801A73E8 从高位到低位依次是 A、R、G、B，十进制值为 128、26、115、232](color-argb.svg)

`EGEARGB(128, 26, 115, 232)` 得到 `0x801A73E8`。Alpha 写在最高 8 位，蓝色分量写在最低 8 位。

:::

## 函数签名

```cpp
color_t EGEARGB(
    BYTE alpha,  // 透明度
    BYTE red,    // 红色分量
    BYTE green,  // 绿色分量
    BYTE blue    // 蓝色分量
);
```

## 参数

- `alpha` 颜色的透明度，取值范围：0 到 255，0表示完全透明，255表示不透明。
- `red` 红色分量，取值范围：0 到 255。
- `green` 绿色分量，取值范围：0 到 255。
- `blue` 蓝色分量，取值范围：0 到 255。

## 返回值

合成的 ARGB 颜色。
