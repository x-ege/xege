# getHWnd

获取绘图窗口句柄。

## 函数签名

```cpp
HWND getHWnd();
```

## 参数

无。

## 返回值

绘图窗口句柄。

## 说明

在 Windows 下，句柄是一个窗口的标识，得到句柄后，可以使用 Windows SDK 中的各种 API 实现对窗口的控制。
macOS 上该类型只是源码兼容别名；当前值是内部 NSWindow 的不透明指针，
不能传给 Win32 API，也不应由调用者释放。

## 示例代码

仅适用于 Windows；跨平台修改标题请使用 setcaption()

```cpp
// 获得窗口句柄
HWND hWnd = getHWnd();
// 使用 API 函数修改窗口名称
SetWindowText(hWnd, TEXT("Hello!"));
```
