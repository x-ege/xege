# newimage

这个函数创建图像，并返回图像的指针 PIMAGE。
创建后如果图像不再使用，需要使用 delimage() 销毁，防止内存泄漏。

## 函数签名

```cpp
PIMAGE newimage();   //创建大小为1x1的图像

PIMAGE newimage(      //创建指定大小的图像
    int width,
    int height
);
```

## 参数

- `width, height` 图像的宽度和高度（单位：像素）

## 返回值

PIMAGE,所创建的图像的指针。
