# ege_path_reset

:::{container} illustrated

清空路径并将路径填充模式设置为 FILLMODE_ALTERNATE。

![空路径添加图形后可以绘制，重置后回到空路径。](vector-lifetime.svg)

重置后仍可向同一路径加入新图形。若不再需要动态创建的路径，请使用 [ege_path_destroy](ege_path_destroy.md)。

:::

## 函数签名

```cpp
void ege_path_reset(
    ege_path* path           // 路径
);
```

## 参数

- `path` 路径的指针

## 返回值

无。
