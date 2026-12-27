# ege_xyprintf

:::{container} illustrated

按 `printf` 的格式规则生成文字，在浮点坐标处以 ARGB 颜色输出。颜色由 [setcolor](../col/setcolor.md) 或 [settextcolor](../col/settextcolor.md) 指定。

![格式串 value:%d 中的占位符被整数 1024 替换，输出 value:1024](font-format.svg)

下方示例把整数 1024 填入 `%d`，将生成的 `value:1024` 输出到 `(10.0, 60.5)`。

:::

## 函数签名

```cpp
void ege_xyprintf(
    float x,
    float y,
    const char* format,
    ...
);
void ege_xyprintf(
    float x,
    float y,
    const wchar_t* format,
    ...
);
```

## 参数

- `x` 文本输出位置的 x 坐标(文本实际位置与文本对齐方式、文本倾斜角度等相关)。
- `y` 文本输出位置的 y 坐标(文本实际位置与文本对齐方式、文本倾斜角度等相关)。
- `format` 格式字符串。
- `...` 要输出的内容的参数（支持多个参数，类似 printf）。

## 返回值

无。

## 示例代码

```cpp
ege_xyprintf(10.0f, 60.5f, "value:%d", 1024);
```
