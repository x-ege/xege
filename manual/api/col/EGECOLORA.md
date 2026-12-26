# EGECOLORA

EGECOLORA 宏用于将 RGB 颜色和透明度合成 ARGB 颜色。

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
