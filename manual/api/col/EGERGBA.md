# EGERGBA

:::{container} illustrated

按红、绿、蓝、Alpha 的顺序传入四个分量，合成 ARGB 颜色。

![0x801A73E8 从高位到低位依次是 A、R、G、B，十进制值为 128、26、115、232](color-argb.svg)

`EGERGBA(26, 115, 232, 128)` 得到 `0x801A73E8`。Alpha 虽然最后传入，仍放在颜色值的最高 8 位。

:::

## 函数签名

```cpp
color_t EGERGBA(
    BYTE red,    // 红色分量
    BYTE green,  // 绿色分量
    BYTE blue,   // 蓝色分量
    BYTE alpha   // 透明度
);
```

## 参数

- `red` 红色分量，取值范围：0 到 255。
- `green` 绿色分量，取值范围：0 到 255。
- `blue` 蓝色分量，取值范围：0 到 255。
- `alpha` 颜色的透明度，取值范围：0 到 255，0 表示完全透明，255 表示不透明。

## 返回值

合成的颜色。
