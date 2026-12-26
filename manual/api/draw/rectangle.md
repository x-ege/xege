# rectangle

画空心矩形。

## 函数签名

```cpp
void rectangle(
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
- `right` 矩形右部 x 坐标。
- `bottom` 矩形下部 y 坐标。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
