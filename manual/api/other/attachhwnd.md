# attachHWND

配合窗口初始化模式 INIT_CHILD 和 INIT_NOBORDER 一起使用，使 EGE 窗口成为其它窗口的子窗口。

仅适用于 Windows。请在首次调用 [initgraph](../env/initgraph.md) 创建窗口前设置父窗口。

## 函数签名

```cpp
int attachHWND(HWND hWnd);
```

## 参数

- `hWnd` 要依附窗口的句柄

## 返回值

Windows 上保存传入的句柄并返回 0。macOS 和 Linux 上返回 `grError`。

## 说明

在 Windows 下，句柄是一个窗口的标识，得到句柄后，可以使用 Windows SDK 中的各种命令实现对窗口的控制。
