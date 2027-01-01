# random

:::{container} illustrated

传入正整数 `n` 时，生成从 0 到 `n - 1` 的随机整数。

![random(4) 只返回整数 0、1、2、3，randomf() 从 0.0 起，不含 1.0。](random-range.svg)

图中 `random(4)` 的结果是 0、1、2、3 中的一个，适合用作长度为 4 的数组下标。需要小数时用 [randomf](randomf.md)。

:::

## 函数签名

```cpp
unsigned int random(unsigned int n = 0);
```

## 参数

- `n` 生成 0 到 n-1 范围内的整数。 如果 n 为 0，则返回 0 到 0xFFFFFFFF 范围内的整数。

## 返回值

一个随机整数。

## 其它说明


另，千万不要自己使用 random() % n 的方式取获得一个范围内的随机数，请使用random(n)，切记。本随机序列的初始化只能调用 randomize() 函数，不能使用 srand()。
