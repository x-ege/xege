# textheight

:::{container} illustrated

测量指定字符串或单个字符的高度，单位为像素。测量时使用目标图像当前的字体设置。

![围住 Ag 24 的虚线框表示测量范围，横向标出 textwidth，纵向标出 textheight](font-metrics.svg)

例如，`textheight("Ag 24")` 给出图中虚线框的高度。该高度可能包含字形上下的空白。测量横向尺寸可用 [textwidth](textwidth.md)。

:::

## 函数签名

```cpp
int textheight(const char* text, PCIMAGE pimg = NULL);
int textheight(const wchar_t* text, PCIMAGE pimg = NULL);
int textheight(char c, PCIMAGE pimg = NULL);
int textheight(wchar_t c, PCIMAGE pimg = NULL);
```

## 参数

- `text`、`c` 要测量的文本内容。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

文本实际占用的像素高度。
