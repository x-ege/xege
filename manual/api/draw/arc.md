# arc

绘制圆弧。线条颜色由 setcolor() 函数或 setlinecolor() 函数指定

## 函数签名

```cpp
void arc(
    int x,
    int y,
    int stangle,
    int endangle,
    int radius,
    PIMAGE pimg = NULL
);
void arcf(
    float x,
    float y,
    float stangle,
    float endangle,
    float radius,
    PIMAGE pimg = NULL
);
```

## 参数

- `x` 圆弧的圆心 x 坐标。
- `y` 圆弧的圆心 y 坐标。
- `stangle` 圆弧的起始角的角度（一周是360°）。
- `endangle` 圆弧的终止角的角度（一周是360°）。
- `radius` 圆弧的半径。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
