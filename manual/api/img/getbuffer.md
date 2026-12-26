# getbuffer

获取图像的缓存区。

## 函数签名

```cpp
color_t* getbuffer(PIMAGE pimg);
const color_t* getbuffer(PCIMAGE pimg);
```

## 参数

- `pimg` 要访问的图像。传入 `PIMAGE` 得到可写缓冲区，传入 `PCIMAGE` 得到只读缓冲区。

## 返回值

图像缓存区首地址，缓存区为一维数组，大小为 图像宽度*图像高度。
在图像中坐标为(x, y) 的像素，为 `buff[y * width + x]`。
