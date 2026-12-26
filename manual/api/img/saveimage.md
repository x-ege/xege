# saveimage

将图像保存到文件中。目前支持 BMP 和 PNG 格式。(如果文件已存在，会覆盖原文件。)

## 函数签名

```cpp
int saveimage(
    PCIMAGE  pimg,
    const char*   filename,
    bool     withAlphaChannel = false
);

int saveimage(
    PCIMAGE  pimg,
    const wchar_t*  filename,
    bool     withAlphaChannel = false
);
```

## 参数

- `pimg` 要保存的图像
- `filename` 保存的图像文件名 如果文件名以 .bmp 结尾，则保存成 BMP 格式。 如果文件名以 .png 结尾，则保存成 PNG 格式。 无后缀名或者其他后缀名，则保存成 PNG 格式。
- `withAlphaChannel` 是否保存图像的透明通道。true: 保存, false: 不保存。默认为不保存。

## 返回值

成功返回 grOk(0)，否则返回非 0 值，若 pimg 传入错误，会引发运行时异常。
