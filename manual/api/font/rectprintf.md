# rectprintf

在指定矩形区域内格式化输出字符串。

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
