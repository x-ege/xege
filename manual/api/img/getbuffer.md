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

指向第一个像素的指针。缓冲区共有 `width * height` 个像素，坐标 `(x, y)` 对应 `buffer[y * width + x]`。

## 示例代码

:::{container} example-output

<img loading="lazy" width="720" height="450" src="../../_static/examples/grayscale.webp" alt="左侧色块由蓝、黄、绿、红四色组成，右侧用不同深浅的灰色呈现，中央的白圆保持不变">

**彩色与灰度**
先把彩色图案画在左边，再用 [rgb2gray](../col/RGBtoGRAY(rgb2gray).md) 逐个改写像素。把循环次数减为 `256 * 128`，右图就只有上半部分会变灰。

:::

[下载 grayscale.cpp](../../demo/grayscale.cpp)

```{literalinclude} ../../demo/grayscale.cpp
:language: cpp
```
