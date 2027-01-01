# HSLtoRGB(hsl2rgb)

:::{container} illustrated

把色相、饱和度和亮度转换为 RGB 颜色。固定 `H = 240°`、`S = 1`，调节亮度可以得到从黑到蓝、再从蓝到白的颜色。

![蓝色色相、饱和度为 1 时，HSL 从黑过渡到蓝再到白，HSV 从黑过渡到深蓝再到蓝](color-models.svg)

看上排，`hsl2rgb(240, 1, 0.5f)` 得到纯蓝。把 `L` 提到 1，结果变成白色。

:::

## 函数签名

```cpp
color_t hsl2rgb(
    float H,
    float S,
    float L
);

#define HSLtoRGB hsl2rgb
```

## 参数

- `H` 原 HSL 颜色模型的 Hue(色相) 分量，0.0 ≤ H ＜ 360.0。
- `S` 原 HSL 颜色模型的 Saturation(饱和度) 分量，0.0 ≤ S ≤ 1.0。
- `L` 原 HSL 颜色模型的 Lightness(亮度) 分量，0.0 ≤ L ≤ 1.0。

## 返回值

对应的 RGB 颜色。

## 说明

HSL 又称 HLS。
HSL 的颜色模型如图所示：

![HSLtoRGB(hsl2rgb) 示意图](hsl.jpg)

H 是英文 Hue 的首字母，表示色相，即组成可见光谱的单色。红色在 0 度，绿色在 120 度，蓝色在 240 度，以此方向过渡。
S 是英文 Saturation 的首字母，表示饱和度，等于 0 时为灰色。在最大饱和度 1 时，具有最纯的色光。
L 是英文 Lightness 的首字母，表示亮度，等于 0 时为黑色，等于 0.5 时是色彩最鲜明的状态，等于 1 时为白色。

## 示例代码

参见[第 19 课 · 绘画渐变色和彩虹](../../tutorial/19.md)。
