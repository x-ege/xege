# getwidth

:::{container} illustrated

返回图像的宽度，单位为像素。宽度表示每一行有多少个像素。

![宽 4 的图像中每行有 4 个像素，第二行从下标 4 开始](img-buffer.svg)

图中每行 4 个像素，横坐标从 0 到 3。用 [getbuffer](getbuffer.md) 访问下一行同一列时，数组下标增加 4。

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

图像宽度。
