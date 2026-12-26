# getlinestyle

获取当前线形。

## 函数签名

```cpp
void getlinestyle(
    int* linestyle, unsigned short* pattern = NULL, int* thickness = NULL,
    PCIMAGE pimg = NULL);
```

## 参数

- `linestyle` 返回当前线型。详见 setlinestyle。
- `pattern` 返回当前自定义线形数据。
- `thickness` 返回当前线形宽度。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
