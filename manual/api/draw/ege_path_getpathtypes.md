# ege_path_getpathtypes

获取路径上所有控制点的类型。

## 函数签名

```cpp
unsigned char* ege_path_getpathtypes(
    const ege_path* path,              // 路径
    unsigned char* types = NULL        // 用于存储路径控制点类型的缓冲区首地址
);
```

## 参数

- `path` 路径的指针
- `types` 用于存储路径控制点类型的缓冲区首地址。需要能容纳所有控制点类型，缓冲区创建前可通过 [ege_path_pointcount](ege_path_pointcount.md) 获取路径控制点个数。 如果参数为 NULL，则函数会通过动态内存分配创建一个控制点类型数组，函数返回值即 为该数组首地址，不再使用时需要释放内存。

## 返回值

存储路径控制点类型的缓冲区首地址。如果 types 参数为 NULL，则缓冲区为函数创建，
后续需要手动释放内存。
