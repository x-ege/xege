# resize_f

:::{container} illustrated

调整图像尺寸，省去 [resize](resize.md) 的背景色填充。尺寸改变后，像素内容未定义。若下一步会覆盖整张图，可以使用这个函数。

![resize_f 只改变尺寸，不会把原来的圆放大，也不保证新像素为背景色](img-resize.svg)

原视口覆盖整张图且未启用裁剪时，视口会随尺寸调整。若需重置自定义视口，请调用 [setviewport](../env/setviewport.md)。

:::

## 函数签名

```cpp
int resize_f(PIMAGE pimg, int width, int height);
```

## 参数

- `pimg` 要调整大小的图像，不能为 NULL。
- `width, height` 图像新尺寸

## 返回值

成功返回 0，否则返回非 0，若 pimg 传入错误，会引发运行时异常。
