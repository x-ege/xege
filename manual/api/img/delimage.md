# delimage

:::{container} illustrated

释放 [newimage](newimage.md) 创建的图像。图中的 [PIMAGE 和 PCIMAGE](PIMAGE.md) 指向同一张图像，只需释放一次。

![可写指针和只读指针共同指向一张图像。释放图像后，两者都会失效。](img-access.svg)

释放后，两个指针和 [getbuffer](getbuffer.md) 返回的像素指针都会失效。请勿继续读写或再次释放。

:::

## 函数签名

```cpp
void delimage(
    PCIMAGE pimg
);
```

## 参数

- `pimg` 要销毁的图像的指针。

## 返回值

无。
