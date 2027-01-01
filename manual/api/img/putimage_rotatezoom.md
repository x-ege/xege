# putimage_rotatezoom

:::{container} illustrated

旋转并等比缩放图像。图中选择源图中心 `(0.5, 0.5)` 作为旋转中心，将它放到目标图的 `(xDest, yDest)`。

![黑点表示中心，向右的箭头顺时针旋转四分之一圈后向下，最右侧再缩小一半](img-rotation.svg)

中图和右图的旋转角均为 π/2。将 `zoom` 从 1 改为 0.5 后，箭头的宽和高都减半，中心位置不变。

:::

## 函数签名

```cpp
int putimage_rotatezoom(
    PIMAGE  imgDest,                 // 目标 IMAGE 对象指针
    PCIMAGE imgTexture,              // 纹理 IMAGE 对象指针
    int   xDest,                     // 绘制位置的 x 坐标
    int   yDest,                     // 绘制位置的 y 坐标
    float xCenter,                   // 旋转中心在源图像纹理坐标系上的x坐标
    float yCenter,                   // 旋转中心在源图像纹理坐标系上的y坐标
    float radian,                    // 旋转弧度
    float zoom,                      // 缩放倍数
    bool  transparent = false,       // 是否跳过采样值为 0 的像素
    int   alpha = -1,                // 透明度
    bool  smooth = false             // 是否进行平滑处理
);
```

## 参数

- `imgDest` 绘制的目标图像，如果为NULL则绘制到窗口
- `imgTexture` 源图像。该操作不会改变源图像。
- `xDest, yDest` 旋转中心在目标图像上的位置（像素坐标）
- `xCenter, yCenter` 旋转中心在源图像上的纹理坐标。左上角为 (0.0, 0.0)，正中央为 (0.5, 0.5)，右下角为 (1.0, 1.0)。
- `radian` 旋转角度，单位为弧度。正值表示顺时针旋转。
- `zoom` 源图像绘制时的缩放倍数，1.0 为不缩放。
- `transparent` `true` 时跳过采样值为 0 的像素，`false` 时不做此检查。
- `alpha` 设置图像整体透明度，如果为 0，表示源图像完全透明，如果为 256，表示源图像完全不透明。 -1 表示不进行透明处理，相当于完全不透明。
- `smooth` 是否对图像进行平滑处理。旋转后绘制出的图像可能带有锯齿，失真，设为 1 可启用平滑处理。

## 返回值

成功返回 0 ，否则返回非 0 值，若 imgDest 或 imgTexture 传入错误，会引发运行时异常。

## 示例代码

:::{container} example-output

<video controls muted playsinline preload="none" aria-label="蓝色支杆顶端的红黄风叶绕同一个轴心旋转" poster="../../_static/examples/windmill.webp" src="../../_static/examples/windmill.mp4"></video>

**迎风转动的纸风车**
风叶只画一次。每帧把源图中心 `(0.5, 0.5)` 固定到支杆顶端 `(360, 190)`。把 `angle` 后的缩放倍数从 `1` 改成 `0.7f`，观察轴心的位置。

:::

[下载 windmill.cpp](../../demo/windmill.cpp)

```{literalinclude} ../../demo/windmill.cpp
:language: cpp
```
