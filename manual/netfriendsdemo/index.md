# 社区作品

以下三个程序附有运行画面和源码，可离线下载。编译方法见[安装与配置](../setup/index.md)，更多示例见[示例程序](../demo/index.md)。

## 图形与动画

:::{container} samples

- <a href="../_static/examples/fractal_leaf.webp"><img class="black-canvas" loading="lazy" src="../_static/examples/fractal_leaf.webp" alt="密集的彩色小点在黑色背景上组成蕨叶"></a>

  **分形叶子**

  菊花老怪用反复迭代得到的点，画出一片由小叶组成的蕨叶。

  [fractal_leaf.cpp](fractal_leaf.cpp)

- <a href="../_static/examples/littleballs.mp4"><img class="black-canvas" loading="lazy" src="../_static/examples/littleballs.webp" alt="带彩色尾迹的小球从中心向四周散开"></a>

  **小球弹幕**

  菊花老怪让小球从中心散开。按空格增加小球，观察模糊处理留下的轨迹。

  [littleballs.cpp](littleballs.cpp)

- <a href="../_static/examples/doufuguolyl_barrage.mp4"><img class="black-canvas" loading="lazy" src="../_static/examples/doufuguolyl_barrage.webp" alt="白色小球从中心向外移动，形成旋转的螺旋线"></a>

  **螺旋弹幕**

  doufuguolyl（豆腐果）逐次改变小球的发射角度，让排列的点形成螺旋。

  [doufuguolyl_barrage.cpp](doufuguolyl_barrage.cpp)

:::

“小球弹幕”的随附源码显式写入不透明的 Alpha 值，让模糊后的彩色轨迹在 macOS 上也能显示。

## 源码压缩包

以下两个项目由 wysaid 提供，随手册分发。

- [直线和球的碰撞检测](wysaid_collisiondetect.7z)　绘制线段，观察小球碰撞后的反弹。原版在 macOS 上可能看不到小球。
- [迷宫求解](wysaid_mazelock.7z)　包含示例迷宫和 Windows 工程，使用 Win32 对话框选择文件。

## 小游戏

以下作品由原作者托管，需要联网访问。

- [拼图游戏——忆_碎碎念](http://pan.baidu.com/share/link?shareid=121619&uk=3910166560)
- [扫雷——Ltabsyy](https://github.com/Ltabsyy/MineSweeper)
- [数织——Ltabsyy](https://github.com/Ltabsyy/Nonogram)
- [迷宫——Ltabsyy](https://github.com/Ltabsyy/Maze)
- [MC红石模拟器——Ltabsyy](https://github.com/Ltabsyy/Minecraft-Redstone-Simulator)
- [数字华容道——Ltabsyy](https://github.com/Ltabsyy/HuaRongRoad)
- [舒尔特方格——Ltabsyy](https://github.com/Ltabsyy/SchulteGrid)
