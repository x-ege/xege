# EGEGRAYA

:::{container} illustrated

按灰度、Alpha 的顺序合成 ARGB 灰色。三个颜色分量始终相等。

![将灰度 96 以三种 Alpha 混入白底，A 为 0 时圆不可见，128 时浅灰，255 时保留原灰色](color-gray.svg)

`EGEGRAYA(96, 128)` 与 `EGEAGRAY(128, 96)` 相同。将它混入白底，得到图中间的浅灰色。

:::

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
