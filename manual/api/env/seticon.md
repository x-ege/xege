# seticon

设置窗口图标。

此接口使用 Windows 资源 ID，仅在 Windows 实现。macOS 和 Linux 上调用不会更改图标。

## 函数签名

```cpp
void seticon(int icon_id);
```

## 参数

- `icon_id` 图标资源 ID。传入 0 时使用系统默认应用图标。

## 返回值

无。
