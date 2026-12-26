# ege_enable_aa

对图像设置开启或关闭抗锯齿绘图功能。
开启抗锯齿可使得高级函数绘制出的图形边缘更加平滑。
（只对 ege_ 前缀的高级绘图函数有效）

## 函数签名

```cpp
void ege_enable_aa(
    bool enable,
    PIMAGE pimg = NULL
);
```

## 参数

- `enable` 是否设置抗锯齿，true 表示开启抗锯齿，false表示停用抗锯齿。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
