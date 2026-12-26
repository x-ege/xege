# setbkmode

设置输出文字时的背景模式。

## 函数签名

```cpp
void setbkmode(
    int bkMode,
    PIMAGE pimg = NULL
);
```

## 参数

- `bkMode` 指定输出文字时的背景模式，可以是以下值：

| 值 | 描述 |
| --- | --- |
| OPAQUE（默认） | 文字输出时带着背景色块。背景色块的颜色可用 setfontbkcolor(), setbkcolor() 设置。 |
| TRANSPARENT | 文字输出时无背景色块 |

- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
