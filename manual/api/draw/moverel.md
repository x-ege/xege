# moverel

移动当前点。有些绘图操作会从“当前点”开始，这个函数可以设置该点。

## 函数签名

```cpp
void moverel(
    int dx,
    int dy,
    PIMAGE pimg = NULL
);
```

## 参数

- `dx` 将当前点沿 x 轴移动 dx。
- `dy` 将当前点沿 y 轴移动 dy。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
