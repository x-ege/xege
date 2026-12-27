# textwidth

:::{container} illustrated

测量指定字符串或单个字符的宽度，单位为像素。测量时使用目标图像当前的字体设置。

![围住 Ag 24 的虚线框表示测量范围，横向标出 textwidth，纵向标出 textheight](font-metrics.svg)

先用 [setfont](setfont.md) 选好字体，再调用 `textwidth("Ag 24")`。如果还需要文字区域的高度，用同一段文字调用 [textheight](textheight.md)。

:::

## 函数签名

```cpp
int textwidth(const char* text, PCIMAGE pimg = NULL);
int textwidth(const wchar_t* text, PCIMAGE pimg = NULL);
int textwidth(char c, PCIMAGE pimg = NULL);
int textwidth(wchar_t c, PCIMAGE pimg = NULL);
```

## 参数

- `text`、`c` 要测量的文本内容。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

文本实际占用的像素宽度。
