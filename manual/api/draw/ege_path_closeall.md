# ege_path_closeall

:::{container} illustrated

闭合路径中所有未闭合的图形单元（终点与起点用直线连接）。

![两组开放的折线中，左图只闭合最后一组，右图将两组分别闭合。](vector-close.svg)

右图各自连接两个单元的首尾，单元之间没有连线。只需闭合当前单元时用 [ege_path_close](ege_path_close.md)。

:::

## 函数签名

```cpp
void ege_path_closeall(
    ege_path* path           // 路径
);
```

## 参数

- `path` 路径的指针

## 返回值

无。
