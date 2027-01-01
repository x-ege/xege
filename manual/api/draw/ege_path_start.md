# ege_path_start

:::{container} illustrated

在路径中开始新的图形单元。要闭合上一单元，需先调用 [ege_path_close](ege_path_close.md)。

![上方为两个分离的图形单元，下方绿色连线将前一段的末点连到下一段的起点。](vector-connect.svg)

图中上方先开始一个新单元，两个单元之间没有连线。若直接追加下一条线段，可能出现下方的绿色连线。

:::

## 函数签名

```cpp
void ege_path_start(
    ege_path* path           // 路径
);
```

## 参数

- `path` 路径的指针

## 返回值

无。
