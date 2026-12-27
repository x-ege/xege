# setbkmode

:::{container} illustrated

设置文字的背景模式。`OPAQUE` 在文字后面绘制背景色块，`TRANSPARENT` 保留文字下方的图像。

![上方的文字有紫色底，下方的文字露出原来的青色矩形](../../tutorial/text-background.svg)

用 [setfontbkcolor](setfontbkcolor.md) 指定文字背景色。两种模式的完整示例见[文字和背景模式](../../tutorial/7.md)。

:::

## 函数签名

```cpp
void setbkmode(int bkMode, PIMAGE pimg = NULL);
```

## 参数

- `bkMode` 指定输出文字时的背景模式，可以是以下值：

| 值 | 描述 |
| --- | --- |
| OPAQUE（默认） | 文字输出时带着背景色块。背景色块的颜色可用 setfontbkcolor(), setbkcolor() 设置。 |
| TRANSPARENT | 文字输出时无背景色块 |

- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
