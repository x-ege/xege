# xyprintf

:::{container} illustrated

按 `printf` 的格式规则生成文字，在指定的整数坐标输出。

![格式串 value:%d 中的占位符被整数 1024 替换，输出 value:1024](font-format.svg)

例如，`xyprintf(10, 60, "value:%d", 1024)` 在 `(10, 60)` 输出 `value:1024`。要在矩形内排版，使用 [rectprintf](rectprintf.md)。

:::

## 函数签名

```cpp
void xyprintf(
    int x,
    int y,
    const char* format,
    ...
);
void xyprintf(
    int x,
    int y,
    const wchar_t* format,
    ...
);
```

## 参数

- `x` 文本输出位置的 x 坐标(文本实际位置与文本对齐方式、文本倾斜角度等相关)。
- `y` 文本输出位置的 y 坐标(文本实际位置与文本对齐方式、文本倾斜角度等相关)。
- `format` 格式字符串。
- `...` 要输出的文本内容参数（支持多个参数，类似 printf）。

## 返回值

无。
