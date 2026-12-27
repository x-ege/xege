# putimage_alphafilter

:::{container} illustrated

用另一张图作掩码，逐像素控制预乘源图与目标图的混合比例。源图与掩码都从 `(xSrc, ySrc)` 开始读取。

![上排掩码低 8 位依次为 0、128、255，下排蓝色源图在白底上分别不可见、半透明和完全可见](img-mask.svg)

掩码取像素值的低 8 位。图中源图为不透明蓝色，掩码为 0 时保留白底，为 128 时显示浅蓝色，为 255 时显示原蓝色。

:::

## 函数签名

```cpp
int putimage_alphafilter(
    PIMAGE imgDest,    // 目标 IMAGE 对象指针
    PCIMAGE imgSrc,    // 源 IMAGE 对象指针
    int xDest,         // 绘制位置的 x 坐标
    int yDest,         // 绘制位置的 y 坐标
    PCIMAGE imgalpha,  // 提供透明度(alpha)值的图像
    int xSrc,          // 绘制内容在 IMAGE 对象中的左上角 x 坐标
    int ySrc,          // 绘制内容在 IMAGE 对象中的左上角 y 坐标
    int widthSrc,      // 绘制内容在源 IMAGE 对象中的宽度
    int heightSrc      // 绘制内容在源 IMAGE 对象中的高度
);
```

## 参数

- `imgDest` 要进行半透明混合的目标图像，如果为 NULL 则表示操作窗口上的图片
- `imgSrc` 要进行半透明混合的源图像，该操作不会改变源图像
- `xDest, yDest` 要开始进行混合的目标图像坐标，该坐标是混合区域的左上角
- `imgalpha` 提供 alpha 值的图像。图像中像素值不再作为颜色，而是取低 8 位(取值范围：0 到 255)作为 alpha 值。
- `xSrc, ySrc, widthSrc, heightSrc` 描述要进行此操作的源图像矩形区域。 如果 widthSrc 和 heightSrc 小于等于 0，则为源图像从(xSrc, ySrc) 至右下角的区域。

## 返回值

成功返回 0。掩码指针为空时返回 `grNullPointer`。请确保源图像指针有效。

## 示例代码

:::{container} example-output

<img loading="lazy" width="720" height="450" src="../../_static/examples/mask.webp" alt="从左到右是方形帆船图、黑底白圆掩码和圆形舷窗里的帆船">

**圆形舷窗**
左边是原图，中间是掩码，右边是合成结果。把白色圆的填充色改为 `EGEGRAY(128)`，舷窗内的帆船和海面都会变淡。

:::

[下载 mask.cpp](../../demo/mask.cpp)

```{literalinclude} ../../demo/mask.cpp
:language: cpp
```
