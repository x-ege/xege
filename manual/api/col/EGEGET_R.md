# EGEGET_R

:::{container} illustrated

从 ARGB 颜色值中提取红色分量。从左到右每两位十六进制数分成一组，读取第 2 组。

![0x801A73E8 从高位到低位依次是 A、R、G、B，十进制值为 128、26、115、232](color-argb.svg)

`EGEGET_R(0x801A73E8)` 取出 `0x1A`，返回十进制数 `26`。

:::

## 函数签名

```cpp
color_t EGEGET_R(color_t color);
```

## 参数

- `color` ARGB 颜色。

## 返回值

ARGB 颜色中的红色分量，值的范围 0 到 255。
