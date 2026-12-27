# RGBtoGRAY(rgb2gray)

:::{container} illustrated

按红、绿、蓝分量的不同权重计算灰度，四舍五入后用它同时填充三个颜色通道。

![纯红、纯绿、纯蓝转换后的灰度值分别为 76、150、29](color-luma.svg)

灰度取 `0.299 × R + 0.587 × G + 0.114 × B` 的舍入值。绿色分量的权重最高，所以纯绿转成灰色后最亮。返回颜色的 Alpha 为 255。

:::

## 函数签名

```cpp
color_t rgb2gray(
    color_t rgb
);

#define  RGBtoGRAY rgb2gray
```

## 参数

- `rgb` 原 RGB 颜色。

## 返回值

对应的灰度颜色。

## 示例代码

[彩色与灰度](../img/getbuffer.md#示例代码)遍历像素缓冲区，展示四种颜色转为灰度后的明暗差异。
