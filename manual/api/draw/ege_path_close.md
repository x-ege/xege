# ege_path_close

:::{container} illustrated

如果路径中的当前图形单元未闭合，则将其闭合（终点与起点用直线连接）。

![两组开放的折线中，左图只闭合最后一组，右图将两组分别闭合。](vector-close.svg)

图中每条路径有两个图形单元，第二个是当前单元。左图仅在它的首尾间补上一条绿色线段。

:::

## 函数签名

```cpp
void ege_path_close(
    ege_path* path           // 路径
);
```

## 参数

- `path` 路径的指针

## 返回值

无。
