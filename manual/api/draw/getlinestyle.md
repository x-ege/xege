# getlinestyle

:::{container} illustrated

读取当前线型。将变量地址传给 `linestyle`，就能得到 [setlinestyle](setlinestyle.md) 设定的线型。图中四条线的粗细相同，线段、点与空白的排列方式不同。

![由上至下为 SOLID_LINE 实线、CENTER_LINE 短划线、DOTTED_LINE 点线、DASHED_LINE 点划线](classic-styles.svg)

还可以传入 `pattern` 和 `thickness` 的地址，分别读取自定义线型的位模式和整数线宽。

:::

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
