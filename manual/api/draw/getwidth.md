# getwidth

:::{container} illustrated

读取图像的像素宽度。以宽 320 像素的图像为例，使用默认视口时，最左列的 `x` 为 0，最右列的 `x` 为 319。

![默认视口下，宽 320 高 200 的图像从左上角的 (0, 0) 到右下角的 (319, 199)](classic-size.svg)

遍历各列时用 `x < getwidth()` 作为上界条件。行数由 [getheight](getheight.md) 返回。

:::

## 函数签名

```cpp
int getwidth(
    PCIMAGE pimg = NULL
);
```

## 参数

- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

图片宽度。
