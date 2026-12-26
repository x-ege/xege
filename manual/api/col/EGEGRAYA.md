# EGEGRAYA

由透明度和灰度值生成对应的 ARGB 颜色。

## 函数签名

```cpp
color_t EGEGRAYA(
    BYTE gray,    // 灰度值
    BYTE alpha    // 透明度
);
```

## 参数

- `gray` 灰度值，取值范围：0 到 255。
- `alpha` 透明度，取值范围：0 到 255，0表示完全透明，255表示不透明。

## 返回值

合成的ARGB灰色。
