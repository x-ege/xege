# setfillcolor

设置当前填充颜色。

## 函数签名

```cpp
void setfillcolor(
    color_t color,
    PIMAGE pimg = NULL
);
```

## 参数

- `color` 填充颜色。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 示例代码

设置填充色为蓝色。

```cpp
setfillcolor(BLUE);
```
