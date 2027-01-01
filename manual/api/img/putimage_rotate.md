# putimage_rotate

:::{container} illustrated

将源图的旋转中心放在目标像素 `(xDest, yDest)`，再绕该点旋转。源图中心用比例表示，左上角为 `(0, 0)`，正中央为 `(0.5, 0.5)`。

![黑点表示中心，向右的箭头顺时针旋转四分之一圈后向下，最右侧再缩小一半](img-rotation.svg)

图中取正中央为旋转中心，`radian` 设为 π/2，箭头由朝右变为朝下。右图的缩小效果需要 [putimage_rotatezoom](putimage_rotatezoom.md)。

:::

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
- `radian` 旋转角度，单位为弧度。正值表示顺时针旋转。
- `transparent` `true` 时跳过采样值为 0 的像素，`false` 时不做此检查。
- `alpha` 图像整体透明度。0 表示完全透明，256 表示完全不透明，默认值 -1 表示不进行透明处理。
- `smooth` 是否对图像进行平滑处理。旋转后绘制出的图像可能带有锯齿，失真，设为 1 可启用平滑处理。

## 返回值

成功返回0，否则返回非0，若imgdest或imgsrc传入错误，会引发运行时异常。
