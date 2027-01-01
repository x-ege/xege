# EGEGRAY

:::{container} illustrated

用同一个灰度值设置红、绿、蓝三个分量。生成的颜色完全不透明。

![将灰度 96 以三种 Alpha 混入白底，A 为 0 时圆不可见，128 时浅灰，255 时保留原灰色](color-gray.svg)

右侧的圆用 `EGEGRAY(96)` 表示，颜色值为 `0xFF606060`。若要调整透明度，使用 [EGEGRAYA](EGEGRAYA.md)。

:::

## 函数签名

```cpp
color_t EGEGRAY(
    BYTE gray    // 颜色的灰度值
);
```

## 参数

- `gray` 灰度值 ，取值范围：0 到 255。

## 返回值

对应的 RGB 灰色。
