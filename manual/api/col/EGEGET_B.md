# EGEGET_B

:::{container} illustrated

从 ARGB 颜色值中提取蓝色分量。这个分量位于颜色值的最低 8 位。

![0x801A73E8 从高位到低位依次是 A、R、G、B，十进制值为 128、26、115、232](color-argb.svg)

`EGEGET_B(0x801A73E8)` 取出 `0xE8`，返回十进制数 `232`。

:::

## 函数签名

```cpp
color_t EGEGET_B(color_t color);
```

## 参数

- `color` ARGB 颜色

## 返回值

ARGB 颜色中的蓝色分量，值的范围 0 到 255。
