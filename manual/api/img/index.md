# 图像处理

| 函数或类型 | 说明 | 最低版本要求 |
| --- | --- | --- |
| [PIMAGE, PCIMAGE](PIMAGE.md) | 保存图像的对象 |  |
| [newimage](newimage.md) | 创建图像 |  |
| [delimage](delimage.md) | 销毁图像 |  |
| [getimage](getimage.md) | 从屏幕 / 文件 / 资源 / PIMAGE中获取图像 |  |
| [getimage_pngfile](getimage_pngfile.md) | 从png文件中获取图像 |  |
| [putimage](putimage.md) | 绘制指定图像 |  |
| [putimage_withalpha](putimage_withalpha.md) | 绘制带透明通道的图像 |  |
| [putimage_alphablend](putimage_alphablend.md) | 以半透明方式绘制指定图像 |  |
| [putimage_alphafilter](putimage_alphafilter.md) | 根据提供的 alpha，将源图像和目标图像进行混合 | 20.08 |
| [putimage_transparent](putimage_transparent.md) | 以透明方式绘制指定图像 |  |
| [putimage_alphatransparent](putimage_alphatransparent.md) | 以透明/半透明方式绘制指定图像 |  |
| [putimage_rotate](putimage_rotate.md) | 将图像旋转后绘制 |  |
| [putimage_rotatezoom](putimage_rotatezoom.md) | 将图像旋转缩放后绘制 |  |
| [putimage_rotatetransparent](putimage_rotatetransparent.md) | 将图像旋转缩放后以透明方式绘制 | 24.04 |
| [resize](resize.md) | 调整图像尺寸 |  |
| [resize_f](resize_f.md) | 调整图像尺寸，不进行背景色填充 | 24.04 |
| [getwidth](getwidth.md) | 获取图像宽度 |  |
| [getheight](getheight.md) | 获取图像高度 |  |
| [getbuffer](getbuffer.md) | 获取图像缓存区 |  |
| [ege_setalpha](../col/ege_setalpha.md) | 设置图像透明通道 |  |
| [saveimage](saveimage.md) | 保存图像 |  |
| [savepng](savepng.md) | 保存 PNG 图像 |  |
| [savebmp](savebmp.md) | 保存 BMP 图像 | 24.04 |
| [imagefilter_blurring](imagefilter_blurring.md) | 对指定图像进行图像模糊滤镜操作 |  |
| [三元光栅操作码](rop.md) | 介绍三元光栅操作码 |  |

```{toctree}
:hidden:
:glob:

*
```
