# ege_setpattern_pathgradient

设置高级函数颜色填充模式为路径渐变颜色填充模式。
有效区域为由点包围成的多边形区域，区域内容颜色渐变填充。
填充区域在有效区域内才能正确填充，在有效区域外填充区域不能保证填充正确。

## 函数签名

```cpp
void ege_setpattern_pathgradient(
    ege_point center, color_t centerColor, int count, const ege_point* points,
    int colorCount, const color_t* pointColors, PIMAGE pimg = NULL);
```

## 参数

- `center，centerColor` 中心点的坐标及颜色
- `count，points` 围成区域的多边形的点的个数和坐标
- `colorCount,pointColors` 多边形每个点对应的颜色。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
