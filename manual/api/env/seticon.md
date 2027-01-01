# seticon

:::{container} illustrated

用 Windows 资源 ID 设置窗口图标。图中标题左侧的小图标来自程序资源，标题文字由 [setcaption](setcaption.md) 设置。

![窗口标题栏左侧为程序图标，旁边是标题，白色区域是绘图区。](env-title.svg)

传入 0 可使用系统默认应用图标。此接口仅在 Windows 实现，macOS 和 Linux 上调用不会更改图标。

:::

## 函数签名

```cpp
void seticon(int icon_id);
```

## 参数

- `icon_id` 图标资源 ID。传入 0 时使用系统默认应用图标。

## 返回值

无。
