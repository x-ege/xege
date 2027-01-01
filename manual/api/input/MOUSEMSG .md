# MOUSEMSG 结构体

:::{container} illustrated

[GetMouseMsg](getmousemsg.md) 返回的兼容结构。新代码建议使用 [mouse_msg](mouse_msg.md) 和 [getmouse](getmouse.md)。

![在 640 × 480 窗口的中心按下左键，指针坐标为 (320, 240)](../../tutorial/mouse-position.svg)

图中左键按下时，`uMsg` 为 `WM_LBUTTONDOWN`，`x` 和 `y` 分别为 `320` 和 `240`。

:::

## 类型定义

```cpp
struct MOUSEMSG {
    UINT uMsg;
    bool mkCtrl, mkShift;
    bool mkLButton, mkMButton, mkRButton;
    bool mkXButton1, mkXButton2;
    short x, y, wheel;
};
```

## 成员

- `x`、`y` 鼠标坐标。
- `wheel` 滚轮增量。
- `mkCtrl`、`mkShift` 修饰键状态。
- `mkLButton`、`mkMButton`、`mkRButton` 左键、中键、右键状态。
- `mkXButton1`、`mkXButton2` 两个扩展按钮的状态。
- `uMsg` 表示消息类型。常见值见下表。

| 值 | 含义 |
| --- | --- |
| WM_MOUSEMOVE | 鼠标移动消息。 |
| WM_MOUSEWHEEL | 鼠标滚轮拨动消息。 |
| WM_LBUTTONDOWN | 左键按下消息。 |
| WM_LBUTTONUP | 左键弹起消息。 |
| WM_LBUTTONDBLCLK | 左键双击消息。 |
| WM_MBUTTONDOWN | 中键按下消息。 |
| WM_MBUTTONUP | 中键弹起消息。 |
| WM_MBUTTONDBLCLK | 中键双击消息。 |
| WM_RBUTTONDOWN | 右键按下消息。 |
| WM_RBUTTONUP | 右键弹起消息。 |
| WM_RBUTTONDBLCLK | 右键双击消息。 |
