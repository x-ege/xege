# savepng

:::{container} illustrated

将图像保存为 PNG 文件。默认只保存 RGB 三个通道，传入 `true` 可同时保存 Alpha 通道。同名文件会被覆盖。

![同一片半透明蓝色，左边只保存颜色，右边保留 Alpha，可以透出下方的绿色条纹。](img-export.svg)

图中把保存的半透明蓝色圆放在绿条上预览。只有设置 `withAlphaChannel = true`，才能透过圆看到绿条。

:::

## 函数签名

```cpp
int savepng(
    PCIMAGE  pimg,
    const char*   filename,
    bool     withAlphaChannel = false
);

int savepng(
    PCIMAGE  pimg,
    const wchar_t*  filename,
    bool     withAlphaChannel = false
);
```

## 参数

- `pimg` 要保存的图像
- `filename` 保存的图像文件名
- `withAlphaChannel` 是否保存图像透明度通道，true: 保存, false: 不保存。默认为不保存。

## 返回值

成功返回0，否则返回非0，若pimg传入错误，会引发运行时异常。
