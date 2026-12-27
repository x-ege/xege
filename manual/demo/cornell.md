# 康奈尔盒的光线追踪

:::{container} illustrated

让光线从相机穿过像素，找到它最先碰到的物体。画面左侧按材质计算颜色，右侧用相同的交点画出网格。

![康奈尔盒左侧是金属球和方块的渲染结果，右侧是同一视角下的球面和墙面网格](../_static/examples/cornell.webp)

**切换视图**　按 ← 看网格，按 → 看光线追踪结果。按空格键回到对照图，按 Esc 退出。

:::

## 示例代码

[下载 cornell.cpp](cornell.cpp)

```{literalinclude} cornell.cpp
:language: cpp
```

## 运行与调整

:::{container} illustrated

参考[安装与配置](../setup/index.md)，选择 C++17 并开启编译优化。程序在 CPU 上计算首帧，通过 [getbuffer](../api/img/getbuffer.md) 写入像素。按键时用 [putimage](../api/img/putimage.md) 显示已经算好的画面。

![银球映出两侧的红绿墙面，金球立在方块上，右下方的玻璃球透出折射后的场景](../_static/examples/cornell-render.webp)

**观察玻璃球**　`trace` 分别追踪反射和折射的光线。看球的边缘，顶灯的倒影比球心处更明显。

:::

每个像素默认取 `5 × 5` 个样本。把 `samples` 改成 `2` 再运行，首帧会更快出现，球的轮廓和地面阴影也会更粗糙。

首页的对照图由 Blender 离线路径追踪生成。这个示例用 C++ 计算光线与球体、方块和墙面的交点，近似计算环境遮蔽和墙面反射光，因此明暗与首页略有差异。
