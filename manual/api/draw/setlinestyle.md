# setlinestyle

:::{container} illustrated

设置线型和线宽。图中 `CENTER_LINE` 使用等长的短划，`DOTTED_LINE` 使用点，`DASHED_LINE` 则把短划和点交替排列。

![由上至下为 SOLID_LINE 实线、CENTER_LINE 短划线、DOTTED_LINE 点线、DASHED_LINE 点划线](classic-styles.svg)

自定义线型时选 `USERBIT_LINE`，再通过 `pattern` 指定哪些位置画线。用 [getlinestyle](getlinestyle.md) 可读回设置。

:::

## 函数签名

```cpp
void setlinestyle(
    int linestyle, unsigned short pattern = 0, int thickness = 1, PIMAGE pimg = NULL);
```

## 参数

- `linestyle` 线型，可以是以下值：

| 值 | 含义 |
| --- | --- |
| SOLID_LINE | 线形为实线。 |
| CENTER_LINE | 线形为：－－－－－－－－－－－－ |
| DOTTED_LINE | 线形为：·············· |
| DASHED_LINE | 线形为：－·－·－·－·－·－· |
| NULL_LINE | 线形为不可见。 |
| USERBIT_LINE | 线形样式是自定义的，依赖于 pattern 参数。 |

- `pattern` 自定义线形数据。 自定义规则：该数据为 WORD 类型，共 16 个二进制位，每位为 1 表示画线，为 0 表示空白。从低位到高位表示从起始到终止的方向。 仅当线型为 USERBIT_LINE 时该参数有效。

- `thickness` 线条宽度。

- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 示例代码

```cpp
setlinestyle(DASHED_LINE, 0, 3);
```
