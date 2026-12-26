# fillcircle

绘制填充圆。
线条颜色由 setcolor() 函数或 setlinecolor() 函数指定，填充颜色由 setfillcolor() 函数指定。

## 函数签名

```cpp
void fillcircle(
    int x,
    int y,
    int radius,
    PIMAGE pimg = NULL
);

void fillcirclef(
    float x,
    float y,
    float radius,
    PIMAGE pimg = NULL
);
```

## 参数

- `x` 圆的圆心 x 坐标。
- `y` 圆的圆心 y 坐标。
- `radius` 圆的半径。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
