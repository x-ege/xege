# ege_path_inpath

判断点是否在路径填充区域内部。

## 函数签名

```cpp
bool ege_path_inpath(const ege_path* path, float x, float y);
bool ege_path_inpath(const ege_path* path, float x, float y, PCIMAGE pimg);
```

## 参数

- `path` 路径的指针
- `x, y` 点的坐标
- `pimg` 目标图像。路径填充区域受所设置的路径填充模式影响，因此为图像设置的不同填充 模式可能会得到不同的结果。

## 返回值

无。
