# pieslice

画填充圆扇形。

## 函数签名

```cpp
void pieslice(
    int x,
    int y,
    int stangle,
    int endangle,
    int radius,
    PIMAGE pimg = NULL
);
void pieslicef(
    float x,
    float y,
    float stangle,
    float endangle,
    float radius,
    PIMAGE pimg = NULL
);
```

## 参数

- `x` 圆扇形的圆心 x 坐标。
- `y` 圆扇形的圆心 y 坐标。
- `stangle` 圆扇形的起始角的角度。
- `endangle` 圆扇形的终止角的角度。
- `radius` 圆扇形的半径。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
