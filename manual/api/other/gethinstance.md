# getHInstance

EGE 主进程的实例句柄。

此接口用于 Windows。

## 函数签名

```cpp
HINSTANCE getHInstance();
```

## 参数

无。

## 返回值

Windows 上初始化绘图窗口后返回应用程序实例句柄。macOS 和 Linux 上返回空句柄。
