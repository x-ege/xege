# showmouse

:::{container} illustrated

控制图形窗口内的鼠标指针是否可见。

![同一个蓝色圆环，左图隐藏指针，右图显示圆心处的指针](input-cursor.svg)

调用 `showmouse(0)` 隐藏指针，调用 `showmouse(1)` 显示指针。两次调用都不会改变已经画好的圆。

:::

## 函数签名

```cpp
int showmouse(int bShow);
```

## 参数

- `bShow` 是否显示鼠标指针，取以下值：

| 值 | 含义 |
| --- | --- |
| FALSE (0) | 不显示鼠标指针 |
| TRUE (1) | 显示鼠标指针 |

（初始化后，鼠标指针默认设置为显示）

## 返回值

上一次调用时设置的值，第一次调用的话返回 1。
