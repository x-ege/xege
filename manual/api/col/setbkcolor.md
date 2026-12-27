# setbkcolor

:::{container} illustrated

设置窗口或图像的背景色，同时将其中颜色等于原背景色的像素替换为新颜色。

![深绿色背景换成深蓝色后，粉色扇形保持不变](../../tutorial/background-swap.svg)

[第 6 课](../../tutorial/6.md)在按键后改变背景色。扇形内部和边框的颜色与原背景不同，所以它们保持不变。

:::

## 函数签名

```cpp
void setbkcolor(color_t color, PIMAGE pimg = NULL);
```

## 参数

- `color` 指定要设置的背景颜色。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
