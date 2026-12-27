# HSVtoRGB(hsv2rgb)

:::{container} illustrated

把色相、饱和度和明度转换为 RGB 颜色。固定 `H = 240°`、`S = 1`，随着 `V` 增大，颜色由黑变蓝。

![蓝色色相、饱和度为 1 时，HSL 从黑过渡到蓝再到白，HSV 从黑过渡到深蓝再到蓝](color-models.svg)

看下排，`hsv2rgb(240, 1, 0.5f)` 得到深蓝色 `0xFF000080`。要得到纯蓝，令 `V = 1`。

:::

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

- `H` HSV 颜色模型的 Hue(色相) 分量，0.0 ≤ H ＜ 360.0。
- `S` HSV 颜色模型的 Saturation(饱和度) 分量，0.0 ≤ S ≤ 1.0。
- `V` HSV 颜色模型的 Value(明度) 分量，0.0 ≤ V ≤ 1.0。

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
