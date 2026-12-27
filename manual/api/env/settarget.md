# settarget

:::{container} illustrated

指定后续绘图调用的默认目标。用 [newimage](../img/newimage.md) 创建 `img` 后，调用 `settarget(img)`，接下来画的圆就写入这张离屏图像。

![同样的画圆操作，目标为 img 时写入离屏图像，目标为 NULL 时写入窗口的活动绘图页](env-target.svg)

用 `settarget(NULL)` 切回窗口活动页。要把离屏图像画到这一页，还需调用 [putimage](../img/putimage.md)。

:::

## 函数签名

```cpp
int settarget(PIMAGE pbuf);
```

## 参数

- `pbuf` 绘图目标图像。参数为 NULL 时目标为窗口。

## 返回值

当前实现返回 0。释放目标图像前应先调用 `settarget(NULL)` 恢复到当前绘图页。
