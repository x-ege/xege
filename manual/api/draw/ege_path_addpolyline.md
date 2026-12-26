# ege_path_addpolyline

往路径当前图形单元中添加一条折线。

## 说明

如果路径中的当前图形单元没有闭合，会自动在当前图形单元的末尾点与新添加
图形的起始点之间用一条直线连接。
如果不希望自动连接，可以在添加前调用 [ege_path_start](ege_path_start.md) 开始新的图形单元

## 函数签名

```cpp
void ege_path_addpolyline(
    ege_path* path,           // 路径
    int numOfPoints,          // 折线顶点个数
    const ege_point* points   // 折线顶点数组
);
```

## 参数

- `path` 路径
- `numOfPoints` 折线顶点个数，至少为 2
- `points` 折线顶点数组，

## 返回值

无。
