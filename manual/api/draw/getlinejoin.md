# getlinejoin

获取当前设置的线条连接处样式。

## 说明

线条连接处样式，可以是以下值：

| 值 | 含义 |
| --- | --- |
| LINEJOIN_MITER | 尖角（默认） |
| LINEJOIN_BEVEL | 斜角 |
| LINEJOIN_ROUND | 圆角 |

## 函数签名

```cpp
void getlinejoin(line_join_type* linejoin, float* miterLimit, PCIMAGE pimg = NULL);
line_join_type getlinejoin(PCIMAGE pimg = NULL);
```

## 参数

- `linejoin` line_join_type 型变量地址，用于返回所设置的线条连接处样式。
- `miterLimit` float 型变量地址，用于返回设置的尖角长度上限。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

所设置的线条连接处样式
