# ege_gentexture

设置图像生成额外的纹理图像。

## 函数签名

```cpp
void ege_gentexture(
    bool gen,
    PIMAGE pimg = NULL
);
```

## 参数

gen:
是否生成纹理图像。true 表示生成纹理图像。false 表示不生成纹理图像，如果已经生成，则进行销毁。

- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
