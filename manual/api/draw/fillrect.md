# fillrect

绘制填充矩形。
填充颜色由 setfillcolor() 函数指定，边框颜色由 setcolor() 函数指定。

## 函数签名

```cpp
void fillrect(
    int left,
    int top,
    int right,
    int bottom,
    PIMAGE pimg = NULL
);
```

## 参数

- `left` 矩形左部 x 坐标。
- `top` 矩形上部 y 坐标。
- `right` 矩形右部 x 坐标（该点取不到，实际右边界为 right-1 ）。
- `bottom` 矩形下部 y 坐标（该点取不到，实际下边界为 bottom-1 ）。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
