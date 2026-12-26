# setbkcolor

设置窗口（图像）的背景颜色，并且会把窗口（图像）上是原背景色的像素，
转变为新的背景色。

## 函数签名

```cpp
void setbkcolor(
    color_t color,
    PIMAGE pimg = NULL
);
```

## 参数

- `color` 指定要设置的背景颜色。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
