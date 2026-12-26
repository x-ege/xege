# init_console

在 Windows 上初始化并显示控制台窗口。macOS 和 Linux 上仅检测标准输入是否连接终端。

## 函数签名

```cpp
bool init_console();
```

## 参数

无。

## 返回值

| 值 | 描述 |
| --- | --- |
| true | 操作成功 |
| false | 操作失败 |

## 示例代码

以下局部代码打开并显示控制台窗口：

```cpp
init_console();
```
