# putimage_alphablend

:::{container} illustrated

对源图像和目标图像进行透明混合，结果写入目标图像。最后一个参数 `colorType` 默认按预乘 Alpha 格式读取源像素。普通 ARGB 数据请显式传入 `COLORTYPE_ARGB32`。

![四种贴图的对比，整体透明度与忽略黑色像素的效果不同](../../tutorial/image-alpha.svg)

[第 11 课](../../tutorial/11.md)对比了直接复制、半透明混合、指定透明色和两者结合的效果。

:::

## 函数签名

```cpp
int putimage_alphablend(PIMAGE imgDest, PCIMAGE imgSrc,
    int xDest, int yDest, unsigned char alpha,
    color_type colorType = COLORTYPE_PRGB32);

int putimage_alphablend(PIMAGE imgDest, PCIMAGE imgSrc,
    int xDest, int yDest, unsigned char alpha, int xSrc, int ySrc,
    color_type colorType = COLORTYPE_PRGB32);

int putimage_alphablend(PIMAGE imgDest, PCIMAGE imgSrc,
    int xDest, int yDest, unsigned char alpha,
    int xSrc, int ySrc, int widthSrc, int heightSrc,
    color_type colorType = COLORTYPE_PRGB32);

int putimage_alphablend(PIMAGE imgDest, PCIMAGE imgSrc,
    int xDest, int yDest, int widthDest, int heightDest,
    unsigned char alpha, int xSrc, int ySrc, int widthSrc, int heightSrc,
    bool smooth = false, color_type colorType = COLORTYPE_PRGB32);
```

## 参数

| 参数 | 说明 |
| --- | --- |
| `imgDest` | 目标图像。传入 `NULL` 表示当前绘图目标，通常是窗口绘图页，受 [settarget](../env/settarget.md) 影响。 |
| `imgSrc` | 源图像。请提供有效且仍在使用期内的图像指针。 |
| `xDest`、`yDest` | 目标矩形左上角坐标。 |
| `alpha` | 整体不透明度，范围为 0 到 255。0 跳过绘制，255 不再额外降低源像素的不透明度。 |
| `xSrc`、`ySrc` | 源矩形左上角，省略时取 `(0, 0)`。 |
| `widthSrc`、`heightSrc` | 源矩形尺寸。截取局部图像时请显式给出正值。缩放重载中非正值会替换为源图像对应的完整尺寸。 |
| `widthDest`、`heightDest` | 目标尺寸。非正值使用源矩形对应的尺寸。 |
| `smooth` | 缩放时请求平滑采样。不同后端的插值和边缘舍入可能有差异。 |
| `colorType` | 源像素格式。缩放重载指定该参数时须先传 `smooth`，避免枚举值被当作布尔值。 |

## 选择像素格式

- `COLORTYPE_PRGB32` 是默认值。RGB 分量已经乘过 `A / 255`，参见 [alphablend_premultiplied](../col/alphablend_premultiplied.md)。
- `COLORTYPE_ARGB32` 用于未预乘的 ARGB 像素，参见 [alphablend](../col/alphablend.md)。
- `COLORTYPE_RGB32` 忽略源像素的 Alpha 通道，只应用整体不透明度。

例如，半透明红色在未预乘时是 `0x80FF0000`，预乘后是 `0x80800000`。选择错误的格式可能让半透明边缘过亮或过暗。

## 返回值

成功返回 `grOk`（0）。不能通过返回值判断指针是否有效，也不能据此推断一定有像素发生了变化。例如 `alpha` 为 0 时同样返回 `grOk`。

## 示例代码

:::{container} example-output

<img loading="lazy" width="720" height="450" src="../../_static/examples/opacity.webp" alt="三个相同的橙色圆被蓝色矩形部分遮住，蓝色由左到右逐渐加深">

**三档透明度**
三个矩形共用一张源图。`COLORTYPE_RGB32` 忽略源像素的 Alpha，只用 `64`、`144` 和 `224` 控制混合强度。将最后一个值改成 `255`，重叠处就只剩蓝色。

:::

[下载 opacity.cpp](../../demo/opacity.cpp)

```{literalinclude} ../../demo/opacity.cpp
:language: cpp
```

### 白底上的混合效果

把底色换成白色，再比较 `alpha` 为 0、128 和 255 时的结果。

![白底上的蓝色方块从不可见到浅蓝色，再到原蓝色](opacity.svg)
