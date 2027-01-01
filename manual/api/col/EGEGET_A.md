# EGEGET_A

:::{container} illustrated

从 ARGB 颜色值中提取 Alpha 分量。这个分量位于颜色值的最高 8 位。

![0x801A73E8 从高位到低位依次是 A、R、G、B，十进制值为 128、26、115、232](color-argb.svg)

`EGEGET_A(0x801A73E8)` 取出 `0x80`，返回十进制数 `128`。值越小，颜色越透明。

:::

## 函数签名

```cpp
color_t EGEGET_A(color_t color);
```

## 参数

- `color` ARGB 颜色。

## 返回值

ARGB 颜色中的透明度，值的范围 0 到 255。
