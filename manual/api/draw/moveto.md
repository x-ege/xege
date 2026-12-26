# moveto

移动当前点。有些绘图操作会从“当前点”开始，这个函数可以设置该点。

## 函数签名

```cpp
void moveto(
    int x,
    int y,
    PIMAGE pimg = NULL
);
```

## 参数

- `x` 新的当前点 x 坐标。
- `y` 新的当前点 y 坐标。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
