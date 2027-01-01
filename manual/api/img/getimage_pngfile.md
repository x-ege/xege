# getimage_pngfile

:::{container} illustrated

将 PNG 文件读入已有的图像对象。读取成功后，图像的宽高与文件中的像素尺寸一致。

![读取 160 × 90 的 PNG 后，原本 80 × 80 的图像变为 160 × 90。](img-loaded.svg)

图中原有的 80 × 80 图像被替换为 160 × 90。若要在读取时指定缩放尺寸，请使用 [getimage](getimage.md)。

:::

## 函数签名

```cpp
int getimage_pngfile(
    PIMAGE  pimg,
    const char*  filename
);

int getimage_pngfile(
    PIMAGE  pimg,
    const wchar_t*  filename
);
```

## 参数

- `pimg` 图像对象的指针，需要先使用 newimage() 创建图像。
- `filename` 图像文件名

## 返回值

成功返回 0，否则返回非 0，若 pimg 传入错误，会引发运行时异常。
