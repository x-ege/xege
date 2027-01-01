# setfontbkcolor

:::{container} illustrated

设置文字背景色。用 [setbkmode](setbkmode.md) 选择 `OPAQUE`，可以看到字形后面的背景色块。

![两处绿色文字的背景设置相同，上方显示紫色底，下方使用透明模式后露出青色矩形](../../tutorial/text-background.svg)

[第 7 课](../../tutorial/7.md) 将文字背景设成紫色，再切换为 `TRANSPARENT`。若还要设置窗口背景色，先调用 [setbkcolor](setbkcolor.md)，再指定文字背景色。

:::

## 函数签名

```cpp
void setfontbkcolor(
    color_t color,
    PIMAGE pimg = NULL
);
```

## 参数

- `color` 要设置的文字背景颜色。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
