# randomize

:::{container} illustrated

初始化随机数序列。指定相同的种子，按相同顺序调用随机函数，就能重现同一组结果。

![用 42 重新初始化后，连续四次 random(10) 都按相同次序得到 3、7、9、1。](random-seed.svg)

图中每行都先调用 `randomize(42)`，再连续调用四次 [random(10)](random.md)。不调用 `randomize` 时，程序使用固定的默认种子。

:::

## 函数签名

```cpp
unsigned int randomize();

unsigned int randomize(unsigned int seed);
```

## 参数

- `seed` 指定初始化所使用的随机数种子

## 返回值

初始化所使用的随机数种子
