# floodfillsurface

这个函数使用 setfillstyle() 设置的填充方式对区域进行填充。
填充颜色由 setfillcolor() 函数指定。

## 函数签名

```cpp
void floodfillsurface(
    int x,
    int y,
    color_t areacolor,
    PIMAGE pimg = NULL
);
```

## 参数

- `x` 填充的起始点 x 坐标。
- `y` 填充的起始点 y 坐标。
- `areacolor` 填充区域的原本颜色。等于该颜色且与起始点相连所构成的区域，由setfillcolor所设置的颜色来填充。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
