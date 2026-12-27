# ege_setpattern_none

:::{container} illustrated

恢复高级绘图的默认填充模式，使用 [setfillcolor](../col/setfillcolor.md) 指定的颜色。

![取消渐变模式后，同一个形状改用当前设置的纯色填充。](vector-solid.svg)

图中先使用渐变填充，再取消渐变并用同一形状绘制一次。右侧矩形使用预先设定的蓝色。

:::

## 函数签名

```cpp
void ege_setpattern_none(
    PIMAGE pimg = NULL
);
```

## 参数

- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 示例代码

[暮色山丘](ege_setpattern_lineargradient.md#示例代码)画好渐变天空后取消渐变，再给月亮和山丘分别填色。
