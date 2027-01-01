# putimage_transparent

:::{container} illustrated

把指定颜色当作透明色。若源像素的 RGB 和 `transparentColor` 相同，就保留目标像素。比较时忽略 Alpha 通道。

![黑底蓝圆贴到带绿线的白底上，跳过黑色后绿线在圆外可见](img-color-key.svg)

中图把黑色设为透明色，蓝色圆仍遮住绿线。若还要让圆也透出底图，请用 [putimage_alphatransparent](putimage_alphatransparent.md)。

:::

## 函数签名

```cpp
int putimage_transparent(
    PIMAGE imgDest,            // 目标 IMAGE 对象指针
    PCIMAGE imgSrc,            // 源 IMAGE 对象指针
    int xDest,                 // 绘制位置的 x 坐标
    int yDest,                 // 绘制位置的 y 坐标
    color_t transparentColor,     // 变为透明的像素颜色
    int xSrc = 0,              // 绘制内容在 IMAGE 对象中的左上角 x 坐标
    int ySrc = 0,              // 绘制内容在 IMAGE 对象中的左上角 y 坐标
    int widthSrc = 0,          // 绘制内容在源 IMAGE 对象中的宽度
    int heightSrc = 0          // 绘制内容在源 IMAGE 对象中的高度
);
```

## 参数

- `imgDest` 要进行透明混合的目标图像，如果为NULL则表示操作窗口上的图片
- `imgSrc` 要进行透明混合的源图像，该操作不会改变源图像
- `xDest, yDest` 要开始进行混合的目标图像坐标，该坐标是混合区域的左上角
- `transparentColor` 关键色。源图像上为该颜色值的像素，将忽略，不会改写目标图像上相应位置的像素。
- `xSrc, ySrc, widthSrc, heightSrc` 描述要进行此操作的源图像矩形区域（左上角的x, y 坐标，宽度width, 高度 height ）。 如果 widthSrc 和 heightSrc 小于等于 0，则为源图像从(xSrc, ySrc) 至右下角的区域。

## 返回值

成功返回0，否则返回非0，若imgdest或imgsrc传入错误，会引发运行时异常。

## 示例代码

:::{container} example-output

<img loading="lazy" width="720" height="450" src="../../_static/examples/stamps.webp" alt="左边保留深蓝底，中间去掉深蓝底，右侧的黄色圆还透出绿色横条">

**透明色与半透明**
左边直接复制，中间把深蓝设为透明色。右边再用 [putimage_alphatransparent](putimage_alphatransparent.md) 让圆内透出横条。把不透明度从 `128` 改成 `255`，比较中间和右边的圆。

:::

[下载 stamps.cpp](../../demo/stamps.cpp)

```{literalinclude} ../../demo/stamps.cpp
:language: cpp
```
