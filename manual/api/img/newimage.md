# newimage

:::{container} illustrated

创建图像并返回 `PIMAGE`。无参数时创建 1 × 1 的图像。传入宽和高时，每个尺寸最小为 1 像素。

![宽 4 高 3 的图像按行存放，共有 12 个像素](img-buffer.svg)

例如 `newimage(4, 3)` 创建 4 列、3 行的图像，图中数字是各像素在缓冲区的下标。使用完毕后调用 [delimage](delimage.md) 释放图像，避免内存泄漏。

:::

## 函数签名

```cpp
PIMAGE newimage();   //创建大小为1x1的图像

PIMAGE newimage(      //创建指定大小的图像
    int width,
    int height
);
```

## 参数

- `width, height` 图像的宽度和高度（单位：像素）

## 返回值

PIMAGE,所创建的图像的指针。
