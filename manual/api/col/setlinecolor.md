# setlinecolor

设置窗口（图像）的线条颜色。

## 函数签名

```cpp
void setlinecolor(
    color_t color,
    PIMAGE pimg = NULL
);
```

## 参数

- `color` 线条颜色
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
