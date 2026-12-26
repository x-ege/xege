# EGEARGB

EGEARGB 宏用于将透明度和红、绿、蓝颜色分量合成 ARGB 颜色。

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
