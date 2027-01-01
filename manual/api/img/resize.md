# resize

:::{container} illustrated

调整图像尺寸，成功后用背景色填满图像。图中背景色为白色，调整尺寸后蓝色圆消失了。要缩放原图内容，可用 [putimage](putimage.md) 的缩放重载。

![resize 用背景色填充新图，resize_f 不保证新图的像素内容](img-resize.svg)

原视口覆盖整张图且未启用裁剪时，视口会随尺寸调整。若需重置自定义视口，请调用 [setviewport](../env/setviewport.md)。

:::

## 函数签名

```cpp
int resize(
    PIMAGE  pimg,
    int width,
    int height
);
```

## 参数

- `pimg` 要调整大小的图像，不能为NULL。
- `width, height` 图像新尺寸

## 返回值

成功返回0，否则返回非0，若 pimg 传入错误，会引发运行时异常。
