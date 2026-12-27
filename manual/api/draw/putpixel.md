# putpixel

:::{container} illustrated

把给定的颜色直接写到 `(x, y)` 处的一个像素。图中的蓝点在第 3 列、第 2 行，坐标从 0 开始计数，写入时传入 `(2, 1)`。

![像素网格从左上角开始编号，坐标 (2, 1) 为蓝色，(4, 3) 为绿色](classic-pixels.svg)

用 [getpixel](getpixel.md) 读回该点颜色。要把前景色与原像素混合，可用 [putpixel_alphablend](putpixel_alphablend.md)。

:::

## 函数签名

```cpp
void putpixel(
    int x,
    int y,
    color_t color,
    PIMAGE pimg = NULL
);
```

## 参数

- `x` 点的 x 坐标。
- `y` 点的 y 坐标。
- `color` 点的颜色。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 注意事项

`putpixel` 使用相对于[视口](../env/setviewport.md)左上角的坐标。`putpixel_f` 直接使用相对于图像左上角的坐标，调用前应确保坐标在图像范围内。

## 示例代码

:::{container} example-output

<img loading="lazy" width="720" height="450" src="../../_static/examples/berry.webp" alt="粉橙色底上，一颗由红色、绿色和黄色像素组成的草莓">

**像素草莓**
每个数字对应一种颜色。`putpixel` 写入一个像素，[putimage](../img/putimage.md) 将整幅图放大 30 倍。修改调色板中的第 4 种颜色，就能一次改变所有种子的颜色。

:::

[下载 berry.cpp](../../demo/berry.cpp)

```{literalinclude} ../../demo/berry.cpp
:language: cpp
```
