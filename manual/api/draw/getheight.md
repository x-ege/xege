# getheight

:::{container} illustrated

读取图像的像素高度。以高 200 像素的图像为例，使用默认视口时，最上行的 `y` 为 0，最下行的 `y` 为 199。

![默认视口下，宽 320 高 200 的图像从左上角的 (0, 0) 到右下角的 (319, 199)](classic-size.svg)

遍历各行时用 `y < getheight()` 作为上界条件。列数由 [getwidth](getwidth.md) 返回。

:::

## 函数签名

```cpp
int getheight(
    PCIMAGE pimg = NULL
);
```

## 参数

- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

图像的高度。
