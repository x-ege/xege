# show_console

macOS 和 Linux 的终端由宿主管理。`show_console`、`hide_console` 和 `close_console` 在这两个平台上返回 `false`。

显示控制台窗口（配合 hide_console() 使用）

## 函数签名

```cpp
bool show_console();
```

## 参数

无。

## 返回值

| 值 | 描述 |
| --- | --- |
| true | 操作成功 |
| false | 操作失败 |

## 示例代码

以下局部代码显示已隐藏的控制台窗口：

```cpp
show_console();
```
