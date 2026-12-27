# getimage

:::{container} illustrated

从窗口、图像、文件或 Windows 资源中读取图像，保存到目标图像中。

![从窗口中截取 80 × 60 的区域，在 640 × 480 的窗口中平铺](../../tutorial/image-tiles.svg)

[第 9 课](../../tutorial/9.md)先截取 80 × 60 的区域，添加绿色矩形，再用 [putimage](putimage.md) 把它平铺到绘图窗口中。

:::

## 说明

如果目标对象包含多帧图像，那么仅获取第一帧图像。

## 函数签名

```cpp
int getimage(PIMAGE imgDest, int xSrc, int ySrc, int widthSrc, int heightSrc);
int getimage(
    PIMAGE imgDest, PCIMAGE imgSrc, int xSrc, int ySrc, int widthSrc, int heightSrc);
int getimage(
    PIMAGE imgDest, const char* imageFile, int zoomWidth = 0, int zoomHeight = 0);
int getimage(
    PIMAGE imgDest, const wchar_t* imageFile, int zoomWidth = 0, int zoomHeight = 0);
int getimage(
    PIMAGE imgDest, const char* resType, const char* resName, int zoomWidth = 0,
    int zoomHeight = 0);
int getimage(
    PIMAGE imgDest, const wchar_t* resType, const wchar_t* resName, int zoomWidth = 0,
    int zoomHeight = 0);
```

## 参数

- `imgDest` 存放结果的图像，使用 [newimage](newimage.md) 创建。
- `imgSrc` 读取的源图像。省略时可从当前绘图目标截取区域。
- `xSrc, ySrc, widthSrc, heightSrc` 读取区域的左上角和尺寸。
- `imageFile` 图片文件路径。支持的文件格式取决于平台后端。
- `resType, resName` Windows 资源的类型和名称。
- `zoomWidth, zoomHeight` 载入后的宽高，0 表示使用原始尺寸。

## 返回值

| 返回值 | 含义 |
| --- | --- |
| grOk (值为 0) | 读取成功 |
| grAllocError | 读取时内存分配失败 |
| grFileNotFound | 文件不存在 |
| grNullPointer | 指针转换失败 |
| grIOerror | 读取失败 |

## 示例代码

见 [putimage 的示例](putimage.md)。
