# hide_console

macOS 和 Linux 的终端由宿主管理。`show_console`、`hide_console` 和 `close_console` 在这两个平台上返回 `false`。

隐藏控制台窗口（配合show_console使用）

## 函数签名

```cpp
bool hide_console();
```

## 参数

无。

## 返回值

| 值 | 描述 |
| --- | --- |
| true | 操作成功 |
| false | 操作失败 |

## 示例代码

以下局部代码隐藏控制台窗口：

```cpp
hide_console();
```
