# outtextrect

:::{container} illustrated

在指定矩形内排版文字。`(x, y)` 是矩形左上角，`w` 和 `h` 分别是宽度和高度。

![文字框左上角为 (x, y)，宽 w、高 h，框内分两行显示 Score: 42 和 Level: 3](font-rect.svg)

传入 `"Score: 42\nLevel: 3"` 可以指定换行位置。矩形宽度会影响自动换行，超出矩形范围的内容会被裁剪。

:::

## 函数签名

```cpp
void outtextrect(
    int x,
    int y,
    int w,
    int h,
    const char* text,
    PIMAGE pimg = NULL
);
void outtextrect(
    int x,
    int y,
    int w,
    int h,
    const wchar_t* text,
    PIMAGE pimg = NULL
);
```

## 参数

- `x, y, w, h` 指定文本所在的矩形区域
- `text` 要输出的文本内容。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
