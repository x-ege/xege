# ege_path_addpolygon

往路径中添加一个多边形。

## 说明

添加的图形为闭合图形，相当于开始一个新的图形单元然后添加图形并将其闭合。
不会自动与上一个图形单元进行连接，也不会闭合上一个图形单元。

## 函数签名

```cpp
void ege_path_addpolygon(
    ege_path* path,           // 路径
    int numOfPoints,          // 多边形顶点个数
    const ege_point* points   // 多边形顶点数组
);
```

## 参数

- `path` 路径
- `numOfPoints` 多边形顶点个数，至少为 3
- `points` 多边形顶点数组

## 返回值

无。
