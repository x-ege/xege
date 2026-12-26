# getbkcolor

获取窗口(图像)的背景颜色。

## 函数签名

```cpp
color_t getbkcolor(
    PCIMAGE pimg = NULL
);
```

## 参数

- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

窗口(图像)的背景颜色。
