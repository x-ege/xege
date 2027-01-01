# setfillcolor

:::{container} illustrated

为后续绘图设置纯色填充。先用蓝色画一个 [fillcircle](fillcircle.md)，再把填充颜色换成绿色画第二个圆。第一个圆和两个圆的轮廓颜色都保持原样。

![先填充蓝色圆，再把填充色换成绿色画另一个圆，两个圆的边框颜色相同](classic-fillcolor.svg)

用 [getfillcolor](getfillcolor.md) 读取当前填充色。若需要条纹等图案，用 [setfillstyle](setfillstyle.md) 同时指定图案和颜色。

:::

## 函数签名

```cpp
void setfillcolor(
    color_t color,
    PIMAGE pimg = NULL
);
```

## 参数

- `color` 填充颜色。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 示例代码

设置填充色为蓝色。

```cpp
setfillcolor(BLUE);
```

[纸片小鱼](fillpoly.md#示例代码)在画鱼尾、鱼身和鱼鳍前分别更换填充色，沿用同一种轮廓色。
