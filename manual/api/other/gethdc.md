# getHDC

获取 Windows 设备上下文句柄。

## 函数签名

```cpp
HDC getHDC(PCIMAGE pimg = NULL);
```

## 参数

`pimg` 指定图像，省略时使用当前绘图目标。

## 返回值

Windows 上返回设备上下文句柄。macOS 和 Linux 原生后端不提供 Win32 设备上下文。跨平台读写图像像素请使用 [getbuffer](../img/getbuffer.md)。
