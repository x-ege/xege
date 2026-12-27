# imagefilter_blurring

:::{container} illustrated

对指定矩形区域做模糊处理。黑色方格代表要计算的像素。四向模糊参考上下左右的蓝色邻点，八向模糊还会参考对角线上的绿色邻点。

![四向采样取上下左右的邻点，八向采样增加四个对角邻点](img-blur.svg)

例如取 `intensity = 0x40` 时使用四向采样，取 `0xC0` 时使用八向采样。边界上的像素只使用区域内的邻点。

:::

## 函数签名

```cpp
int imagefilter_blurring (
    PIMAGE imgDest,
    int intensity,
    int alpha,
    int xDest = 0,
    int yDest = 0,
    int widthDest = 0,
    int heightDest = 0
);
```

## 参数

- `imgDest` 要进行模糊操作的图片，如果为NULL则表示操作窗口上的图片
- `intensity` 模糊强度。`0` 跳过处理，`0x01` 到 `0x80` 为四向模糊，`0x81` 到 `0xFF` 为八向模糊。
- `alpha` 亮度系数。`0x100` 不额外降低亮度，`0` 跳过处理。
- `xDest, yDest, widthDest, heightDest` 处理区域的左上角和尺寸。宽或高为 0 时按整图对应尺寸计算，再裁到图像边界。四个参数均为 0 时处理整张图。

## 返回值

成功返回0，否则返回非0，若imgdest传入错误，会引发运行时异常。

## 示例代码

:::{container} example-output

<video controls muted playsinline preload="none" aria-label="青色和橙色光点沿交叉曲线往复运动，身后留有逐渐变暗的轨迹" poster="../../_static/examples/trails.webp" src="../../_static/examples/trails.mp4"></video>

**交错的光轨**
先模糊上一帧，用 [ege_setalpha](../col/ege_setalpha.md) 恢复不透明度，再画两个光点。把亮度系数从 `248` 降到 `224`，轨迹消失得更快。

:::

[下载 trails.cpp](../../demo/trails.cpp)

```{literalinclude} ../../demo/trails.cpp
:language: cpp
```
