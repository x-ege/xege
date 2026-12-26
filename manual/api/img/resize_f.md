# resize_f

调整图像的尺寸，调整后，图像内容未定义，视口还原为初始状态。

## 函数签名

```cpp
int resize_f(PIMAGE pimg, int width, int height);
```

## 参数

- `pimg` 要调整大小的图像，不能为 NULL。
- `width, height` 图像新尺寸

## 返回值

成功返回 0，否则返回非 0，若 pimg 传入错误，会引发运行时异常。
