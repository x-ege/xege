# EGEACOLOR

:::{container} illustrated

把 Alpha 和已有的 RGB 颜色合成 ARGB 颜色。第一个参数是新的 Alpha，第二个参数提供红、绿、蓝三个分量。

![0x801A73E8 从高位到低位依次是 A、R、G、B，十进制值为 128、26、115、232](color-argb.svg)

`EGEACOLOR(128, EGERGB(26, 115, 232))` 得到 `0x801A73E8`。原颜色的高 8 位会被替换。

:::

## 函数签名

```cpp
color_t EGEACOLOR(
    BYTE alpha,       // 透明度
    color_t rgbColor  // RGB 颜色
);
```

## 参数

- `alpha` 颜色的透明度，取值范围：0 到 255，数值越小越透明。0 表示完全透明，255 表示不透明。
- `rgbColor` RGB 颜色值。

## 返回值

合成的 ARGB 颜色。
