# ege_path_destroy

:::{container} illustrated

释放由 [ege_path_create](ege_path_create.md)、[ege_path_createfrom](ege_path_createfrom.md) 或 [ege_path_clone](ege_path_clone.md) 创建的路径。

![动态对象需要手动释放，局部对象离开作用域时自动析构。](vector-release.svg)

局部变量 `ege_path path;` 离开作用域时会自动析构。若要清空图形并复用路径，请调用 [ege_path_reset](ege_path_reset.md)。

:::

## 函数签名

```cpp
void ege_path_destroy(
    const ege_path* path           // 路径
);
```

## 参数

- `path` 路径的指针

## 返回值

无。

## 示例代码

```cpp
ege_path* path = ege_path_create();        // 创建路径
ege_drawpath(path);                        // 绘制路径
ege_path_destroy(path);                    // 销毁路径
```
