# EGEACOLOR

EGEACOLOR 宏用于将透明度和 RGB 颜色合成 ARGB 颜色。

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
