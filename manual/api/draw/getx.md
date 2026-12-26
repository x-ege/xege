# getx

获取当前 x 坐标。

## 函数签名

```cpp
int getx(
    PCIMAGE pimg = NULL
);
```

## 参数

- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

当前 x 坐标。
