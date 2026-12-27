# getbuffer

:::{container} illustrated

获取图像的像素缓冲区。像素从左到右、从上到下按行连续存放，数组下标从 0 开始。

![宽 4 高 3 的图像中，坐标 (2, 1) 对应一维缓冲区的下标 6](img-buffer.svg)

图中蓝色像素的坐标为 `(2, 1)`，下标为 `1 × 4 + 2 = 6`。调整尺寸后应重新获取缓冲区指针。

:::

## 函数签名

```cpp
color_t* getbuffer(PIMAGE pimg);
const color_t* getbuffer(PCIMAGE pimg);
```

## 参数

- `pimg` 要访问的图像。传入 `PIMAGE` 得到可写缓冲区，传入 `PCIMAGE` 得到只读缓冲区。

## 返回值

图像缓存区首地址，缓存区为一维数组，大小为 图像宽度*图像高度。
在图像中坐标为(x, y) 的像素，为 `buff[y * width + x]`。
