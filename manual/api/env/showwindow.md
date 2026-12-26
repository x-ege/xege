# showwindow

显示窗口，并将窗口置于顶层。
如果 initgraph() 中的初始化模式包含 INIT_HIDE，那么窗口创建后处于不可见状态，需要调用
showwindow() 显示窗口。如果初始化模式中还设置了 INIT_WITHLOGO，那么窗口在第一次显示时还会
出现 LOGO 动画。

## 函数签名

```cpp
void showwindow();
```

## 参数

无。

## 返回值

无。
