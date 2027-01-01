# 落日与山

:::{container} illustrated

先画天空和太阳，再从远到近填充山峰。后画的山脊遮住太阳的下沿，就有了日落的效果。

![左边的远山遮住落日的下沿，右边的山峰分为向阳面和背光面](../_static/examples/sunset.webp)

**观察山顶**　近山和背光面共用顶点 `(453, 100)`，两侧的渐变从这里分开。

:::

## 示例代码

[下载 sunset.cpp](sunset.cpp)

```{literalinclude} sunset.cpp
:language: cpp
```

## 运行与调整

按[安装与配置](../setup/index.md)完成项目设置，编译运行 `sunset.cpp`。按任意键关闭窗口。

- 把 [ege_fillcircle](../api/draw/ege_fillcircle.md) 的第三个参数从 `78` 改成 `120`，观察太阳被远山遮住的部分。
- 改变 `nearPeak` 和 `shade` 中的山顶坐标，让山峰升高或降低。窗口的 y 轴向下，纵坐标越小，山顶越高。
- 试着给最后一次 [ege_setpattern_lineargradient](../api/draw/ege_setpattern_lineargradient.md) 换一个终点颜色，再看 [ege_fillpoly](../api/draw/ege_fillpoly.md) 填出的背光面。
