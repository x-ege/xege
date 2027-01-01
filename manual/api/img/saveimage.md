# saveimage

:::{container} illustrated

根据文件名保存图像。扩展名为 `.bmp` 时保存为 BMP，其余情况保存为 PNG。同名文件会被覆盖。

![同一片半透明蓝色，左边只保存颜色，右边保留 Alpha，可以透出下方的绿色条纹。](img-export.svg)

图中把保存的半透明蓝色圆放在绿条上预览。只有设置 `withAlphaChannel = true`，才能透过圆看到绿条。

:::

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
