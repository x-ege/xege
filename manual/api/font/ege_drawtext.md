# ege_drawtext

在指定位置输出文本（使用 ARGB 颜色，由 setcolor() 或 settextcolor() 指定）。

## 函数签名

```cpp
void ege_drawtext(
    const char* text,
    float x,
    float y,
    PIMAGE pimg = NULL
);
void ege_drawtext(
    const wchar_t* text,
    float x,
    float y,
    PIMAGE pimg = NULL
);
```

## 参数

- `text` 待绘制的字符串。
- `x` 文本输出位置的 x 坐标(文本实际位置与文本对齐方式、文本倾斜角度等相关)。
- `y` 文本输出位置的 y 坐标(文本实际位置与文本对齐方式、文本倾斜角度等相关)。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 示例代码

```cpp
ege_drawtext("text", 10.0f, 60.5f);
```
