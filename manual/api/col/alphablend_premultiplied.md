# alphablend_premultiplied

:::{container} illustrated

混合两个预乘 Alpha 的 ARGB 颜色。每个输入的红、绿、蓝分量都应已乘以各自的 `A / 255`，输出也采用预乘格式。

![预乘后，Alpha 保持 128，红、绿、蓝由 26、115、232 变成 13、58、116](color-premultiply.svg)

用 `color_premultiply(0x801A73E8)` 得到 `0x800D3A74`。图中只有颜色分量改变。已预乘的颜色可以直接传入，重复预乘会使颜色变暗。

:::

混合公式 (dst 为背景色，src 为前景色, alpha 范围映射到 0.0~1.0)：

```text
A = A(src) + (1.0 - alpha) * A(dst)
R = R(src) + (1.0 - alpha) * R(dst)
G = G(src) + (1.0 - alpha) * G(dst)
B = B(src) + (1.0 - alpha) * B(dst)
```

## 函数签名

```cpp
color_t alphablend_premultiplied(color_t dst, color_t src);
color_t alphablend_premultiplied(color_t dst, color_t src, unsigned char srcAlphaFactor);
```

## 参数

- `dst` 背景色(预乘 alpha 格式)
- `src` 前景色(预乘 alpha 格式)
- `srcAlphaFactor` 前景色透明度系数，范围为 0 ~ 255，对应 0.0~1.0。 混合时前景色各分量先乘以 srcAlphaFactor/255 再进行计算。 当透明度系数为 0 时，前景色透明度为0，当透明度系数为 255 时，前景色透明度保持不变。

## 返回值

混合后的 ARGB 颜色 (预乘 alpha 格式)
