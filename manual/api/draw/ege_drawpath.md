# ege_drawpath

绘制路径，路径颜色由 setcolor() 或 setlinecolor() 指定。

## 函数签名

```cpp
void ege_drawpath(const ege_path* path, PIMAGE pimg = NULL);
void ege_drawpath(const ege_path* path, float x, float y, PIMAGE pimg = NULL);
```

## 参数

- `path` 路径
- `x, y` 目标位置的坐标。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
