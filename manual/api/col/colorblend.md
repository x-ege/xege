# colorblend

:::{container} illustrated

用参数 `alpha` 控制前景色的混合比例。函数只混合红、绿、蓝三个分量，保留背景色的 Alpha。

![白底上的蓝色方块，混合权重依次为 0、128、255，分别显示为白色、浅蓝色和原蓝色](color-mix.svg)

例如，前景为 `EGERGB(26, 115, 232)`，背景为不透明的白色。`alpha` 取 128 时，得到中间的浅蓝色 `0xFF8CB9F3`。

:::

混合公式 (dst 为背景色，src 为前景色, alpha 范围映射到 0.0~1.0)：

```text
R = alpha * R(src) + (1.0 - alpha) * R(dst)
G = alpha * G(src) + (1.0 - alpha) * G(dst)
B = alpha * B(src) + (1.0 - alpha) * B(dst)
A = A(dst)
```

## 说明

另有 [colorblend_f](colorblend_f.md) 函数，用于快速计算。

## 函数签名

```cpp
color_t colorblend(
    color_t dst,         // 背景色
    color_t src,         // 前景色
    unsigned char alpha  // 透明度
);
```

## 参数

- `dst` 背景色
- `src` 前景色
- `alpha` 透明度，范围为 0 ~ 255，共 256 个透明度级别。数值越大，前景色在混合时所占的比例越大。 取 0 时，结果等于背景色。取 255 时，RGB 等于前景色的 RGB，Alpha 仍取自背景色。

## 返回值

混合后的 ARGB 颜色 (alpha 与背景色相同)

## 示例代码

[第 19 课](../../tutorial/19.md)把 360 行对应到 0 至 255 的混合比例，画出从红色过渡到蓝色的渐变。
