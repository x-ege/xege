# settextjustify

设置文本对齐方式。

## 函数签名

```cpp
void settextjustify(
    int horiz,
    int vert,
    PIMAGE pimg = NULL
);
```

## 参数

- `horiz` 水平对齐方式，可选值 LEFT_TEXT (默认), CENTER_TEXT, RIGHT_TEXT

- `vert` 垂直对齐方式，可选值 TOP_TEXT (默认), CENTER_TEXT, BOTTOM_TEXT

| 水平对齐方式 |  | 垂直对齐方式 |  |
| --- | --- | --- | --- |
| LEFT_TEXT (默认) | 左对齐 | TOP_TEXT (默认) | 顶部对齐 |
| CENTER_TEXT | 居中对齐 | CENTER_TEXT | 居中对齐 |
| RIGHT_TEXT | 右对齐 | BOTTOM_TEXT | 底部对齐 |

- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
