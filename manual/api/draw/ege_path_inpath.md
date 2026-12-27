# ege_path_inpath

:::{container} illustrated

判断点是否在路径填充区域内部。

![A 在内部且远离边缘，B 在描边带上，C 在图形外部。](vector-hit.svg)

点 A 位于填充区域内，点 C 在外部。若要判断是否落在蓝色的描边带上，请用 [ege_path_instroke](ege_path_instroke.md)。

:::

## 函数签名

```cpp
bool ege_path_inpath(const ege_path* path, float x, float y);
bool ege_path_inpath(const ege_path* path, float x, float y, PCIMAGE pimg);
```

## 参数

- `path` 路径的指针
- `x, y` 点的坐标
- `pimg` 目标图像。传入图像时，判断会考虑图像的视口和坐标变换。路径内部的范围由[路径填充模式](ege_path_setfillmode.md)决定。

## 返回值

点位于填充区域内时返回 `true`，否则返回 `false`。
