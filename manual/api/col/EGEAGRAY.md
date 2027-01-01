# EGEAGRAY

:::{container} illustrated

按 Alpha、灰度的顺序合成 ARGB 灰色。灰度决定红、绿、蓝三个分量，Alpha 决定混合时的覆盖程度。

![将灰度 96 以三种 Alpha 混入白底，A 为 0 时圆不可见，128 时浅灰，255 时保留原灰色](color-gray.svg)

`EGEAGRAY(128, 96)` 得到 `0x80606060`。中间的圆展示这个颜色与白色背景混合后的效果。

:::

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
