# ege_setpattern_lineargradient

设置高级函数颜色填充模式为线性渐变颜色填充模式。
区域为从以直线为宽的条状区域，颜色由一边向另一边线性渐变。
填充区域在区域内有效。

## 函数签名

```cpp
void ege_setpattern_lineargradient(
    float x1,
    float y1,
    color_t c1,
    float x2,
    float y2,
    color_t c2,
    PIMAGE pimg = NULL
);
```

## 参数

- `x1, y1, c1` 第一个点的坐标及颜色
- `x2, y2, c2` 第二个点的坐标及颜色
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
