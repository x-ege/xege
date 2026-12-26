# getheight

获取图像（窗口）的高度。

## 函数签名

```cpp
int getheight(
    PCIMAGE pimg = NULL
);
```

## 参数

- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

图像的高度。
