# RGBtoHSL(rgb2hsl)

:::{container} illustrated

将 RGB 颜色转换为 HSL，把色相、饱和度和亮度分别写入 `H`、`S`、`L` 指向的变量。

![蓝色色相、饱和度为 1 时，HSL 从黑过渡到蓝再到白，HSV 从黑过渡到深蓝再到蓝](color-models.svg)

例如，纯蓝 `EGERGB(0, 0, 255)` 对应上排中间的色块。转换结果是 `H = 240°`、`S = 1`、`L = 0.5`。

:::

## 函数签名

```cpp
void rgb2hsl(
    color_t rgb,
    float *H,
    float *S,
    float *L
);

#define RGBtoHSL rgb2hsl
```

## 参数

- `rgb` 原 RGB 颜色。
- `H` HSL 颜色模型的 Hue(色相) 分量，范围为 0° 到 360°。纯红在当前实现中返回 360°，与 0° 表示同一色相。
- `S` HSL 颜色模型的 Saturation(饱和度) 分量，0.0 ≤ S ≤ 1.0。
- `L` HSL 颜色模型的 Lightness(亮度) 分量，0.0 ≤ L ≤ 1.0。

## 返回值

无。

## 说明

HSL 详见 hsl2rgb。
