# alphablend

:::{container} illustrated

用前景色自身的 Alpha 混合两个 ARGB 颜色。指定 `srcAlphaFactor` 时，它会先按比例缩放前景色的 Alpha。

![白底上的蓝色方块，混合权重依次为 0、128、255，分别显示为白色、浅蓝色和原蓝色](color-mix.svg)

例如，把 `EGEARGB(128, 26, 115, 232)` 混入不透明的白色，结果是 `0xFF8CB9F3`。若背景半透明，混合还会更新结果的 Alpha。

:::

混合公式 (dst 为背景色，src 为前景色, alpha 范围映射到 0.0~1.0)：

```text
A = alpha * 1.0    + (1.0 - alpha) * A(dst)
R = alpha * R(src) + (1.0 - alpha) * R(dst)
G = alpha * G(src) + (1.0 - alpha) * G(dst)
B = alpha * B(src) + (1.0 - alpha) * B(dst)
```

## 函数签名

```cpp
color_t alphablend(color_t dst, color_t src);
color_t alphablend(color_t dst, color_t src, unsigned char srcAlphaFactor);
```

## 参数

- `dst` 背景色
- `src` 前景色
- `srcAlphaFactor` 前景色透明度系数，范围为 0 ~ 255，对应 0.0~1.0。 混合时前景色的透明度先乘以 srcAlphaFactor/255 再进行计算。 当透明度系数为 0 时，前景色透明度为0，当透明度系数为 255 时，前景色透明度保持不变。

## 返回值

混合后的 ARGB 颜色
