# ege_path_clone

:::{container} illustrated

复制路径，返回副本的指针。

![复制后对副本增加一个圆，原路径仍然只有一个三角形。](vector-copy.svg)

复制三角形路径后，只向副本中添加一个圆。原路径仍是三角形，两者可以分别绘制。

:::

## 说明

通过 ege_path_clone() 创建的路径为动态内存分配，因此当路径不再使用时，需要
调用 ege_path_destroy() 进行销毁，以免发生内存泄漏。

## 函数签名

```cpp
ege_path* ege_path_clone(
    const ege_path* path           // 路径
);
```

## 参数

- `path` 路径的指针

## 返回值

创建的路径的指针。如果 path 参数为 NULL，函数将返回 NULL。
当路径不再使用时，需要调用 ege_path_destroy() 进行销毁，以免发生内存泄漏。

## 示例代码

```cpp
ege_path path1;
ege_path* path2 = ege_path_clone(&path1);  // 复制 path1，指针赋值给 path2
ege_drawpath(path2);                       // 绘制路径 path2

ege_path_destroy(path2);                   // 路径 path2 不再使用，将其销毁

```

## 备注

路径被实现为 C++ 类，可以自动管理内存，因此可以在创建时直接赋值，这样不需要手动管理内存。

```cpp
ege_path path1;
ege_path path2 = path1;
```
