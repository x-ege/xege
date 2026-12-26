# randomize

初始化随机数序列。如果不调用本函数，那么 random() 返回的序列将会是确定不变的。

## 函数签名

```cpp
unsigned int randomize();

unsigned int randomize(unsigned int seed);
```

## 参数

- `seed` 指定初始化所使用的随机数种子

## 返回值

初始化所使用的随机数种子
