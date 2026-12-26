# outtextrect

在指定矩形范围内输出文本。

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
