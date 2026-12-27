# ege_enable_aa

:::{container} illustrated

为图像开启或关闭抗锯齿。此设置适用于带 `ege_` 前缀的高级绘图函数。

![放大后的斜线，左边像素边缘呈阶梯状，右边用不同覆盖率平滑过渡。](vector-aa.svg)

放大观察斜线，关闭时边缘呈阶梯状，开启时边缘像素按覆盖程度显示过渡色。实际效果取决于绘图后端。

:::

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

## 示例代码

在[连续的波纹](ege_bezier.md#示例代码)中把第一个参数改成 `false`，放大比较波峰处的边缘。
