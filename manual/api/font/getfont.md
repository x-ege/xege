# getfont

:::{container} illustrated

将当前字体的属性写入 [LOGFONT](logfont.md) 结构体。可以读取字体名称、高度、字重和样式等设置。

![相同字号的 Aa，左侧字重为 400，右侧字重为 700，右侧笔画更粗](font-weight.svg)

例如，要保留原来的字体和字号，只将常规字改为粗体，可在读取后把 `lfWeight` 改为 700，再将结构体传给 [setfont](setfont.md)。

:::

## 函数签名

```cpp
void getfont(LOGFONTW *font, PCIMAGE pimg = NULL);
void getfont(LOGFONTA *font, PCIMAGE pimg = NULL);
```

## 参数

- `font` 指向 LOGFONT 结构体的指针。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
