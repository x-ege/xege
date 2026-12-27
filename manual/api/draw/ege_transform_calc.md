# ege_transform_calc

:::{container} illustrated

计算一个点应用当前坐标变换之后的位置。

![点 P 从 (30, 20) 移到 (90, 50)，向右 60，向下 30。](vector-translate.svg)

若当前变换只有平移 `(60, 30)`，传入点 `(30, 20)`，返回的坐标就是 `(90, 50)`。

:::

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
