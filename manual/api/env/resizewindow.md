# resizewindow

:::{container} illustrated

改变窗口绘图区的宽度和高度，单位为像素。图中的绘图区原为 320 × 240，调用 `resizewindow(640, 480)` 后，宽和高各增大一倍。

![绘图区从 320 × 240 改为 640 × 480，宽高各增大一倍，原来画的蓝圆需要重绘](env-resize.svg)

改变尺寸会清空相应的绘图页，请按新尺寸重绘。要移动窗口，用 [movewindow](movewindow.md)。

:::

## 函数签名

```cpp
void resizewindow(
    int width,
    int height
);
```

## 参数

- `width` 窗口绘图区域宽度
- `height` 窗口绘图区域高度

## 返回值

无。
