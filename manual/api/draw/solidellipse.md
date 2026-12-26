# solidellipse

绘制无边框填充椭圆。填充颜色由 setfillcolor() 函数指定。

## 函数签名

```cpp
void solidellipse(
    int x,
    int y,
    int xradius,
    int yradius,
    PIMAGE pimg = NULL
);
void solidellipsef(
    float x,
    float y,
    float xradius,
    float yradius,
    PIMAGE pimg = NULL
);
```

## 参数

- `x` 椭圆的圆心 x 坐标。
- `y` 椭圆的圆心 y 坐标。
- `xradius` 椭圆的 x 轴半径。
- `yradius` 椭圆的 y 轴半径。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
