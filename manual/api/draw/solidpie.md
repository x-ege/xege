# solidpie

画无边框的填充饼形。填充颜色由 setfillcolor() 指定。

## 函数签名

```cpp
void solidpie(
    int x, int y, int startAngle, int endAngle, int xRadius, int yRadius,
    PIMAGE pimg = NULL);
void solidpief(
    float x, float y, float startAngle, float endAngle, float xRadius, float yRadius,
    PIMAGE pimg = NULL);
```

## 参数

- `x` 饼形的圆心 x 坐标。
- `y` 饼形的圆心 y 坐标。
- `startAngle` 饼形的起始角的角度。
- `endAngle` 饼形的终止角的角度。
- `xRadius` 饼形的水平半径。
- `yRadius` 饼形的垂直半径。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
