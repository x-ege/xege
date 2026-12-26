# ege_transform_calc

这个函数计算在当前设置的坐标变换下，一个点经过变换后得到的实际坐标。

## 函数签名

```cpp
ege_point ege_transform_calc(ege_point p, PIMAGE pimg = NULL);
ege_point ege_transform_calc(float x, float y, PIMAGE pimg = NULL);
```

## 参数

- `p` 点的坐标
- `x, y` 点的 x, y 坐标
- `pimg` 目标图像，默认为当前绘图目标。

## 返回值

经过变换后的实际坐标
