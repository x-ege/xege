# EGERGBA

EGERGBA 宏用于将红、绿、蓝颜色分量和透明度合成 ARGB 颜色。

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

- `red` 红色分量，取值范围：0 到 255。 green 绿色分量，取值范围：0 到 255。 blue 蓝色分量，取值范围：0 到 255。 alpha 颜色的透明度，取值范围：0 到 255，0 表示完全透明，255 表示不透明。

## 返回值

合成的颜色。
