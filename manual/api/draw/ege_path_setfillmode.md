# ege_path_setfillmode

:::{container} illustrated

设置路径的填充模式。

![两个同向嵌套的圆，奇偶模式留下中心孔，非零缠绕模式填满中心。](vector-mode.svg)

图中两条圆形轮廓的方向相同。中心区域跨过两道边界，奇偶模式将它留空，缠绕模式则会填满它。

:::

## 说明

不同的填充模式决定如何确定一个点是否在区域内部，如果
路径发生交叉、包含等，使用不同的填充模式可能会得到不同的填充结果。

## 函数签名

```cpp
void ege_path_setfillmode(ege_path* path, fill_mode mode);
```

## 参数

- `path` 路径的指针

- `mode` 填充模式，可以设置以下其中一个值：

| 枚举 | 值 | 含义 |
| --- | --- | --- |
| FILLMODE_DEFAULT(默认) | 0 | 等同于 FILLMODE_ALTERNATE |
| FILLMODE_ALTERNATE | 1 | 奇偶交替模式 |
| FILLMODE_WINDING | 2 | 缠绕模式 |

## 返回值

无。
