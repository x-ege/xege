# ege_drawtext

:::{container} illustrated

在指定位置用 ARGB 文字颜色输出字符串。先传入字符串，再传入浮点坐标 `x`、`y`。

![蓝点标出 (x, y)，默认左对齐、顶部对齐时 Hello World 从该点向右下方排布](font-point.svg)

`ege_drawtext("Hello World", 10, 20)` 与 `ege_outtextxy(10, 20, "Hello World")` 的位置相同。颜色由 [setcolor](../col/setcolor.md) 或 [settextcolor](../col/settextcolor.md) 指定。

:::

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
