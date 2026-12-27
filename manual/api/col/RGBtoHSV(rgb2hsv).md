# RGBtoHSV(rgb2hsv)

:::{container} illustrated

将 RGB 颜色转换为 HSV，把色相、饱和度和明度分别写入 `H`、`S`、`V` 指向的变量。

![蓝色色相、饱和度为 1 时，HSL 从黑过渡到蓝再到白，HSV 从黑过渡到深蓝再到蓝](color-models.svg)

例如，纯蓝 `EGERGB(0, 0, 255)` 对应下排最右的色块。转换结果是 `H = 240°`、`S = 1`、`V = 1`。

:::

## 函数签名

```cpp
void rgb2hsv(
    color_t rgb,
    float *H,
    float *S,
    float *V
);

#define RGBtoHSV rgb2hsv
```

## 参数

- `rgb` 原 RGB 颜色。
- `H` HSV 颜色模型的 Hue(色相) 分量，有彩色时 0.0 ≤ H ＜ 360.0。灰度颜色没有确定的色相，当前实现写入 `-360`。
- `S` HSV 颜色模型的 Saturation(饱和度) 分量，0.0 ≤ S ≤ 1.0。
- `V` HSV 颜色模型的 Value(明度) 分量，0.0 ≤ V ≤ 1.0。

## 返回值

无。

## 说明

HSV 详见 hsv2rgb。
