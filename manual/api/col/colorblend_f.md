# colorblend_f

:::{container} illustrated

快速混合两个颜色的 RGB 分量。用参数 `alpha` 指定前景色的比例，结果的 Alpha 取自背景色。

![白底上的蓝色方块，混合权重依次为 0、128、255，分别显示为白色、浅蓝色和原蓝色](color-mix.svg)

图中间是 [colorblend](colorblend.md) 的结果 `0xFF8CB9F3`。相同输入下，当前快速算法得到 `0xFF8CB8F3`，绿色分量小 1。

:::

混合公式 (dst 为背景色，src 为前景色, alpha 范围映射到 0.0~1.0)：

```text
R = alpha * R(src) + (1.0 - alpha) * R(dst)
G = alpha * G(src) + (1.0 - alpha) * G(dst)
B = alpha * B(src) + (1.0 - alpha) * B(dst)
A = A(dst)
```

## 说明

计算较为快速但有微小误差，可正常用于颜色混合，但如果是要求混合后像素数值与标准公式
无偏差，那么建议使用 [colorblend](colorblend.md) 函数。

## 函数签名

```cpp
color_t colorblend_f(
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
