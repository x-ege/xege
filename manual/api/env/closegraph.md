# closegraph

隐藏当前图形窗口。当前实现会保留已初始化的绘图环境。再次调用 [initgraph](initgraph.md) 可能复用该窗口。

## 函数签名

```cpp
void closegraph();
```

## 参数

无。

## 返回值

无。

## 示例代码

第一次按键调用 [cleardevice](cleardevice.md)，清空画面并保留窗口。第二次按键调用 `closegraph`，窗口随即隐藏。

[下载 clear.cpp](clear.cpp)

```{literalinclude} clear.cpp
:language: cpp
```
