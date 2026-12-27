# moveto

:::{container} illustrated

把当前点直接移到 `(x, y)`，沿途不画线。调用 `moveto(80, 40)` 后，下一次 [lineto](lineto.md) 就会从 `(80, 40)` 开始画线。

![由 (20, 10) 向右移动 60、向下移动 30 到达 (80, 40)，起止点之间不画线](classic-move.svg)

图中从 `(20, 10)` 出发，也可用相对移动 `moverel(60, 30)` 到达同一点。

:::

## 函数签名

```cpp
void moveto(
    int x,
    int y,
    PIMAGE pimg = NULL
);
```

## 参数

- `x` 新的当前点 x 坐标。
- `y` 新的当前点 y 坐标。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
