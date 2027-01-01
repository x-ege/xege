# rectprintf

:::{container} illustrated

先按格式串生成文字，再将它排入以 `(x, y)` 为左上角、宽 `w` 高 `h` 的矩形。

![文字框左上角为 (x, y)，宽 w、高 h，框内分两行显示 Score: 42 和 Level: 3](font-rect.svg)

例如，用 `"Score: %d\nLevel: %d"` 配合参数 `42, 3` 可得到图中的两行文字。已有完整字符串时可直接使用 [outtextrect](outtextrect.md)。

:::

## 函数签名

```cpp
void rectprintf(
    int x,
    int y,
    int w,
    int h,
    const char* format,
    ...
);

void rectprintf(
    int x,
    int y,
    int w,
    int h,
    const wchar_t* format,
    ...
);
```

## 参数

- `x, y, w, h` 要输出字符串所在的矩形区域
- `format` 格式字符串。
- `...` 要输出的内容的参数，类似 printf。

## 返回值

无。
