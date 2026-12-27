# putimage_withalpha

:::{container} illustrated

按源图每个像素自身的 Alpha 通道绘制。图中的三个蓝色圆分别使用 0、128 和 255，底下的绿线从完全可见到被圆遮住。

![三个圆覆盖绿线，源像素的 Alpha 越高，圆内的绿线越不明显](img-alpha.svg)

源像素使用[预乘 Alpha](../col/alphablend_premultiplied.md) 格式。若还要统一调低整张图的不透明度，可用 [putimage_alphablend](putimage_alphablend.md)。

:::

## 函数签名

```cpp
int putimage_withalpha(
    PIMAGE imgDest,     // 目标 IMAGE 对象指针
    PCIMAGE imgSrc,     // 源 IMAGE 对象指针
    int xDest,          // 绘制位置的 x 坐标
    int yDest,          // 绘制位置的 y 坐标
    int xSrc = 0,       // 绘制内容在 IMAGE 对象中的左上角 x 坐标
    int ySrc = 0,       // 绘制内容在 IMAGE 对象中的左上角 y 坐标
    int widthSrc = 0,   // 绘制内容在源 IMAGE 对象中的宽度
    int heightSrc = 0   // 绘制内容在源 IMAGE 对象中的高度
);

int putimage_withalpha(
    PIMAGE imgDest,     // 目标 IMAGE 对象指针
    PCIMAGE imgSrc,     // 源 IMAGE 对象指针
    int xDest,          // 绘制位置的 x 坐标
    int yDest,          // 绘制位置的 y 坐标
    int widthDest,      // 绘制内容在目标 IMAGE 对象中的宽度
    int heightDest,     // 绘制内容在目标 IMAGE 对象中的高度
    int xSrc,           // 绘制内容在 IMAGE 对象中的左上角 x 坐标
    int ySrc,           // 绘制内容在 IMAGE 对象中的左上角 y 坐标
    int widthSrc,       // 绘制内容在源 IMAGE 对象中的宽度
    int heightSrc,      // 绘制内容在源 IMAGE 对象中的高度
    bool smooth = false // 是否进行平滑处理
);
```

## 参数

- `imgDest` 要进行半透明混合的目标图像，如果为NULL则表示操作窗口上的图片
- `imgSrc` 要进行半透明混合的源图像，该操作不会改变源图像
- `xDest, yDest` 要开始进行混合的目标图像坐标，该坐标是混合区域的左上角
- `widthDest, heightDest` 要开始进行混合的目标矩形区域大小
- `xSrc, ySrc, widthSrc, heightSrc` 描述要进行此操作的源图像矩形区域（左上角的x, y 坐标，宽度width, 高度 height ）。 如果 widthSrc 和 heightSrc 小于等于 0，则为源图像从(xSrc, ySrc) 至右下角的区域。
- `smooth` 是否进行平滑处理。

## 返回值

成功返回 0，否则返回非零值。请确保图像指针有效。

## 示例代码

:::{container} example-output

<img loading="lazy" width="720" height="450" src="../../_static/examples/reflection.webp" alt="橙红色的太阳落在水面，水下的半圆逐渐融入深蓝色">

**落日倒影**
水层的 Alpha 从 0 增至 255，每行的 RGB 分量都要按对应的 Alpha 预乘。把 `255u` 改为 `128u`，水中的半圆会更清晰。

:::

[下载 reflection.cpp](../../demo/reflection.cpp)

```{literalinclude} ../../demo/reflection.cpp
:language: cpp
```

[读取 PNG 与 JPG](../../demo/index.md#图像与特效) 中的 `graph_getimage.cpp` 演示了如何载入带 Alpha 通道的 PNG 并缩放绘制。
