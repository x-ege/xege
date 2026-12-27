# ege_path_instroke

:::{container} illustrated

判断点是否在路径边框上。

![A 在内部且远离边缘，B 在描边带上，C 在图形外部。](vector-hit.svg)

图中的点 B 落在蓝色描边带上，A 和 C 都不在描边上。要判断内部区域，使用 [ege_path_inpath](ege_path_inpath.md)。

:::

## 函数签名

```cpp
bool ege_path_instroke(const ege_path* path, float x, float y);
bool ege_path_instroke(const ege_path* path, float x, float y, PCIMAGE pimg);
```

## 参数

- `path` 路径的指针
- `x, y` 点的坐标
- `pimg` 目标图像。传入图像时，判断会考虑图像的线宽、线帽等设置。不传此参数时，按宽度为 1 的实线判断。

## 返回值

点落在描边范围内时返回 `true`，否则返回 `false`。
