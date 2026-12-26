# PIMAGE, PCIMAGE

`PIMAGE` 指向一个可修改的图像对象。通过 `PCIMAGE` 只能读取图像。

## 类型定义

```cpp
typedef IMAGE* PIMAGE;
typedef const IMAGE* PCIMAGE;
```

## 示例代码

在已初始化的窗口中，用 [newimage](newimage.md) 创建一张 100 × 50 像素的图像，填充蓝色后绘制到窗口。使用完毕后调用 [delimage](delimage.md) 释放图像。

```cpp
PIMAGE img = newimage(100, 50);
setbkcolor(BLUE, img);
cleardevice(img);
putimage(0, 0, img);
delimage(img);
```

更多用法见 [putimage](putimage.md) 和[第 9 课 · 使用图像](../../tutorial/9.md)。
