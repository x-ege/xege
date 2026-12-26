# ege_setalpha

为图像中所有像素的颜色设置统一的透明度。

## 函数签名

```cpp
void ege_setalpha(int alpha, PIMAGE pimg = NULL);
```

## 参数

- `alpha` 透明度，取值范围： 0 到 255，0 为完全透明，255 为不透明。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
