# setbkcolor_f

设置窗口（图像）的背景颜色。
仅设置 cleardevice() 所使用的颜色，不会替换图像中的像素颜色。
调用 setbkcolor_f() 后再调用 cleardevice()  即可将整个图像填充成新的背景颜色。

## 函数签名

```cpp
void setbkcolor_f(
    color_t color,
    PIMAGE pimg = NULL
);
```

## 参数

- `color` 指定要设置的背景颜色。注意，该设置会同时影响文字背景色。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
