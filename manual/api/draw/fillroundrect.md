# fillroundrect

绘制填充圆角矩形。
矩阵内部填充颜色由 setfillcolor() 指定，边框颜色由 setcolor() 函数指定

## 函数签名

```cpp
void fillroundrect(
    int left, int top, int right, int bottom, int radius, PIMAGE pimg = NULL);
void fillroundrect(
    int left, int top, int right, int bottom, int xRadius, int yRadius,
    PIMAGE pimg = NULL);
```

## 参数

- `left` 矩形左部 x 坐标。
- `top` 矩形上部 y 坐标。
- `right` 矩形右部 x 坐标（该点取不到，实际右边界为right-1）。
- `bottom` 矩形下部 y 坐标（该点取不到，实际下边界为bottom-1）。
- `radius` 两个方向共用的圆角半径。
- `xRadius` 圆角的x方向半径
- `yRadius` 圆角的y方向半径
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 示例代码

```cpp
fillroundrect(40, 40, 240, 160, 20, 12);
```
