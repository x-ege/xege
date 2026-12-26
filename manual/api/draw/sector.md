# sector

画填充椭圆扇形。

## 函数签名

```cpp
void sector(
    int x,
    int y,
    int stangle,
    int endangle,
    int xradius,
    int yradius,
    PIMAGE pimg = NULL
);
void sectorf(
    float x,
    float y,
    float stangle,
    float endangle,
    float xradius,
    float yradius,
    PIMAGE pimg = NULL
);
```

## 参数

- `x` 椭圆扇形的圆心 x 坐标。
- `y` 椭圆扇形的圆心 y 坐标。
- `stangle` 椭圆扇形的起始角的角度。
- `endangle` 椭圆扇形的终止角的角度。
- `xradius` 椭圆扇形的 x 轴半径。
- `yradius` 椭圆扇形的 y 轴半径。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
