# settextjustify

:::{container} illustrated

设置文字相对输出位置的水平和垂直对齐方式。保持横坐标不变，改变水平对齐方式，就能让文字的左端、右端或中心落在同一条竖线上。

![四行文字共用横坐标 300，中间两行以同一点为右上角和左下角](../../tutorial/text-align.svg)

[第 17 课](../../tutorial/17.md) 在同一点分别使用 `RIGHT_TEXT, TOP_TEXT` 和 `LEFT_TEXT, BOTTOM_TEXT`。前者的文字位于点的左下方，后者位于右上方。

:::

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
