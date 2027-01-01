# PIMAGE, PCIMAGE

:::{container} illustrated

`PIMAGE` 指向可修改的图像。通过 `PCIMAGE` 只能读取图像。两种指针可以指向同一个 `IMAGE` 对象。

![可读写的 PIMAGE 和只读的 PCIMAGE 指向同一张图像](img-access.svg)

把 `PIMAGE` 赋给 `PCIMAGE` 不会复制像素。[释放图像](delimage.md)后，指向它的所有指针都失效。

:::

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
