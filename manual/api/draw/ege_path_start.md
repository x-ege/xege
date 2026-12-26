# ege_path_start

在路径中开始新的图形单元。

在开始新的图形单元前并不会主动闭合当前图形单元，如果要闭合当前图形单元，
请使用 [ege_path_close](ege_path_close.md)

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
