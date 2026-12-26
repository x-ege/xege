# HSVtoRGB(hsv2rgb)

该函数用于转换 HSV 颜色为 RGB 颜色。

## 函数签名

```cpp
color_t hsv2rgb(
    float H,
    float S,
    float V
);

#define HSVtoRGB hsv2rgb
```

## 参数

- `H` 原 HSL 颜色模型的 Hue(色相) 分量，0.0 ≤ H ＜ 360.0。
- `S` 原 HSL 颜色模型的 Saturation(饱和度) 分量，0.0 ≤ S ≤ 1.0。
- `V` 原 HSL 颜色模型的 Value(明度) 分量，0.0 ≤ L ≤ 1.0。

## 返回值

对应的 RGB 颜色。

## 说明

HSV 又称 HSB。
HSV 的颜色模型如图所示：

![HSVtoRGB(hsv2rgb) 示意图](hsv.jpg)

H 是英文 Hue 的首字母，表示色相，即组成可见光谱的单色。红色在 0 度，绿色在 120 度，蓝色在 240 度，以此方向过渡。
S 是英文 Saturation 的首字母，表示饱和度，等于 0 时为灰色。在最大饱和度 1 时，每一色相具有最纯的色光。
V 是英文 Value 的首字母，表示明度，等于 0 时为黑色，在最大明度 1 时，是色彩最鲜明的状态。

## 示例代码

HSV 颜色模型类似于 HSL。可参考[第 19 课](../../tutorial/19.md)中用 HSL 绘制彩虹的示例。
