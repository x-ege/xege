# EGECOLORA

:::{container} illustrated

给已有颜色指定新的 Alpha，保留原来的红、绿、蓝三个分量。

![0x801A73E8 从高位到低位依次是 A、R、G、B，十进制值为 128、26、115、232](color-argb.svg)

`EGECOLORA(EGERGB(26, 115, 232), 128)` 得到 `0x801A73E8`。与 [EGEACOLOR](EGEACOLOR.md) 相比，两个参数的顺序正好相反。

:::

## 函数签名

```cpp
color_t EGECOLORA(
    color_t rgbColor,    // RGB 颜色
    BYTE alpha           // 透明度
);
```

## 参数

- `rgbColor` RGB 颜色值。
- `alpha` 颜色的透明度，取值范围：0 到 255，0 表示完全透明，255 表示不透明。

## 返回值

合成的 ARGB 颜色。
