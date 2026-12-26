# putimage_rotate

绘制旋转后的图像

## 函数签名

```cpp
int putimage_rotate(
    PIMAGE imgDest, PCIMAGE imgTexture, int xDest, int yDest, float xCenter,
    float yCenter, float radian, bool transparent = false, int alpha = -1,
    bool smooth = false);
```

## 参数

- `imgDest` 绘制的目标图像，如果为NULL则绘制到窗口
- `imgTexture` 要绘制的源图像，该操作不会改变源图像
- `xDest, yDest` 旋转中心在目标图像上的位置
- `xCenter, yCenter` 旋转中心在源图像纹理坐标系上的位置
- `radian` 旋转的弧度,
- `transparent` 是否使用图像透明通道, 设置为1可以绘制带透明通道的纹理图像，设置为0时忽略图像的透明通道。
- `alpha` 设置图像透明度值，如果为0x0，表示源图像完全透明，如果为0xFF，表示源图像完全不透明，-1表示不进行透明处理。
- `smooth` 是否对图像进行平滑处理。旋转后绘制出的图像可能带有锯齿，失真，设为 1 可启用平滑处理。

## 返回值

成功返回0，否则返回非0，若imgdest或imgsrc传入错误，会引发运行时异常。
