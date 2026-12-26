# putpixel_savealpha

设置像素点的颜色。（仅改变 RGB 通道值，保留该像素原有的 alpha 通道值）。

## 函数签名

```cpp
void putpixel_savealpha(
    int x,
    int y,
    color_t color,
    PIMAGE pimg = NULL
);
```

## 参数

- `x` 点的 x 坐标。
- `y` 点的 y 坐标。
- `color` 像素点的 RGB 颜色（忽略 Alpha 值）。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 其它说明

另有高速版的putpixel_savealpha_f函数，参数一样，作用一样，但不进行相对坐标变换和边界检查
（如果越界绘图，要么画错地方，要么程序结果莫名其妙，甚至直接崩溃）
并且必须在窗口锁定绘图模式下才能使用，否则将发生不可预知的结果。
