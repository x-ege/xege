# getheight

:::{container} illustrated

返回图像的高度，单位为像素。高度表示图像有多少行。

![高 3 的图像含三行像素，最后一行对应下标 8 到 11](img-buffer.svg)

图中有 3 行，纵坐标从 0 到 2。结合 [getwidth](getwidth.md) 返回的宽度 4，可以算出图像共有 12 个像素。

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

图片高度。
