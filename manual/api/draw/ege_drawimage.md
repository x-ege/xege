# ege_drawimage

:::{container} illustrated

以 Alpha 混合方式将源图像绘制到另一幅图像或窗口上。

![同一幅带半透明圆的图像按原尺寸和横向拉伸两种方式绘制，背景条纹在圆内仍可见。](vector-stretch.svg)

指定目标宽高后，源图像会缩放到目标尺寸。图中只改变宽度，圆变成椭圆，半透明部分仍透出底色。

:::

## 函数签名

```cpp
// 绘制图像
void ege_drawimage(
    PCIMAGE srcimg,         // 源图像指针
    int xDest,              // 绘制位置的 x 坐标
    int yDest,              // 绘制位置的 y 坐标
    PIMAGE pimg = NULL      //目标图像指针，NULL表示绘制到屏幕
);

// 绘制图像(拉伸)
void ege_drawimage(
    PCIMAGE srcimg,         // 源图像指针
    int xDest,              // 绘制位置的 x 坐标
    int yDest,              // 绘制位置的 y 坐标
    int widthDest,          // 绘制的宽度
    int heightDest,         // 绘制的高度
    int xSrc,               // 绘制内容在 IMAGE 对象中的左上角 x 坐标
    int ySrc,               // 绘制内容在 IMAGE 对象中的左上角 y 坐标
    int widthSrc,           // 绘制内容在源 IMAGE 对象中的宽度
    int heightSrc,          // 绘制内容在源 IMAGE 对象中的高度
    PIMAGE pimg = NULL      //目标图像指针，NULL表示绘制到屏幕
);
```

## 参数

（详见各重载函数原型内的注释）

## 返回值

无。

## 示例代码

:::{container} example-output

<img loading="lazy" width="720" height="450" src="../../_static/examples/crop.webp" alt="左侧橙子上的方框圈出叶片和高光，右侧将框内画面放大两倍">

**放大橙子的一角**
从源图的 `(96, 16)` 开始，截取 128 × 128 像素，画到右侧 256 × 256 的区域。把源图起点改为 `(0, 0)`，观察右侧画面向哪里移动。

:::

[下载 crop.cpp](../../demo/crop.cpp)

```{literalinclude} ../../demo/crop.cpp
:language: cpp
```
