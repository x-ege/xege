# randomf

:::{container} illustrated

生成大于等于 0.0 且小于 1.0 的随机浮点数。

![random(4) 只返回整数 0、1、2、3，randomf() 从 0.0 起，不含 1.0。](random-range.svg)

图中实心点表示可以取到的端点，空心点表示取不到的端点。要从四个整数中选一个，可直接用 [random(4)](random.md)。

:::

## 函数签名

```cpp
double randomf();
```

## 参数

无

## 返回值

一个 0.0 到 1.0 之间的随机浮点数，0.0 取得到，1.0 取不到。

## 其它说明

本随机序列的初始化只能调用 randomize() 函数，不能使用 srand()。
