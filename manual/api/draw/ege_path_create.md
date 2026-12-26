# ege_path_create

创建一个路径，并返回路径的指针。

## 说明

通过 ege_path_create() 创建的路径为动态内存分配，因此当路径不再使用时，需要
调用 ege_path_destroy() 进行销毁，以免发生内存泄漏。

## 函数签名

```cpp
ege_path* ege_path_create();
```

## 参数

无。

## 返回值

创建的路径的指针。
当路径不再使用时，需要调用 ege_path_destroy() 进行销毁，以免发生内存泄漏。

## 示例代码

```cpp
ege_path* path = ege_path_create(); // 创建路径
ege_drawpath(path);                 // 绘制路径
ege_path_destroy(path);             // 销毁路径

```

## 备注

路径被实现为 C++ 类，可以自动管理内存以及自动初始化，如下便可创建一个路径。

```cpp
ege_path path;                      // 创建路径
ege_drawpath(&path);                // 绘制路径
```
