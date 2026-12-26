# EGEAGRAY

EGEAGRAY 宏用于将透明度和灰度值合成对应的ARGB颜色。

## 函数签名

```cpp
color_t EGEAGRAY(
    BYTE alpha,  // 透明度
    BYTE gray    // 灰度值
);
```

## 参数

- `alpha` 颜色的透明度，取值范围：0 到 255，0表示完全透明，255表示不透明。
- `gray` 颜色的灰度值，取值范围：0 到 255。

## 返回值

合成的ARGB灰色。
