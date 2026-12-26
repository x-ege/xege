# imagefilter_blurring

对一图片区域进行模糊滤镜操作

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
- `intensity` 模糊度，值越大越模糊。当值在 0x0 - 0x7F之间时，为四向模糊；当值在 0x80 - 0xFF之间时，为八向模糊，运算量会大一倍
- `alpha` 图像亮度。取值为0x100表示亮度不变，取值为0x0表示图像变成纯黑
- `xDest, yDest, widthDest, heightDest` 描述要进行此操作的矩形区域。如果nWidthDest和nHeightDest 为0，表示操作整张图片。

## 返回值

成功返回0，否则返回非0，若imgdest传入错误，会引发运行时异常。
