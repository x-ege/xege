# ege_path_instroke

判断点是否在路径边框上。

## 函数签名

```cpp
bool ege_path_instroke(const ege_path* path, float x, float y);
bool ege_path_instroke(const ege_path* path, float x, float y, PCIMAGE pimg);
```

## 参数

- `path` 路径的指针
- `x, y` 点的坐标
- `pimg` 目标图像。为图像设置不同的线宽，线帽等会影响结果，

## 返回值

无。
