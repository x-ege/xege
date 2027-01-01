# 示例程序

点图片预览，点示例代码或函数名查看源码。[安装与配置](../setup/index.md) · [社区作品](../netfriendsdemo/index.md)

```{toctree}
:hidden:

sunset
filters
cornell
functions
```

(drawing-examples)=
## 基础绘图

:::{container} samples

- <a href="../_static/examples/sunset.webp"><img loading="lazy" src="../_static/examples/sunset.webp" alt="暖黄色的落日半掩在远山后，近处的山峰有浅紫和深紫两面"></a>

  **落日与山**

  用圆和多边形画日落，用渐变表现山峰的明暗。

  [示例代码](sunset.md) [sunset.cpp](sunset.cpp)

- <a href="../_static/examples/peaks.webp"><img loading="lazy" src="../_static/examples/peaks.webp" alt="两座蓝色山峰挡住橙色落日的下半部"></a>

  **山间落日**

  先画太阳，再用两层多边形表现山的远近。

  [ege_fillpoly](../api/draw/ege_fillpoly.md#示例代码) [peaks.cpp](peaks.cpp)

- <a href="../_static/examples/rings.webp"><img loading="lazy" src="../_static/examples/rings.webp" alt="三条同心圆弧分别显示 84%、62% 和 38% 的进度"></a>

  **环形进度条**

  从正上方起笔，把进度换算成圆弧角度。

  [ege_arc](../api/draw/ege_arc.md#示例代码) [rings.cpp](rings.cpp)

- <a href="../_static/examples/fish.webp"><img loading="lazy" src="../_static/examples/fish.webp" alt="薄荷色背景上，一条珊瑚红的小鱼面向右方，鱼尾是黄色三角形"></a>

  **纸片小鱼**

  用六边形和三角形拼出鱼身、鱼鳍和鱼尾。

  [fillpoly](../api/draw/fillpoly.md#示例代码) [fish.cpp](fish.cpp)

- <a href="../_static/examples/orbits.webp"><img loading="lazy" src="../_static/examples/orbits.webp" alt="深蓝色背景上，三条同心轨道围绕黄色太阳，每条轨道上各有一颗行星"></a>

  **行星轨道**

  用同一个圆心画三条轨道，再把行星放在圆周上。

  [circle](../api/draw/circle.md#示例代码) [orbits.cpp](orbits.cpp)

- <a href="../_static/examples/trend.webp"><img loading="lazy" src="../_static/examples/trend.webp" alt="薄荷色底上，深绿色折线依次经过七个点，末端用橙色标出"></a>

  **七点折线图**

  用七对坐标画出折线，用橙色标记最后一个点。

  [polyline](../api/draw/polyline.md#示例代码) [trend.cpp](trend.cpp)

- <a href="../_static/examples/pulse.webp"><img loading="lazy" src="../_static/examples/pulse.webp" alt="九根高低不同的圆角竖条沿同一水平中线排列，中间最高的一根为橙色"></a>

  **圆角音柱**

  沿水平中线画出九根音柱，分别调整它们的高度。

  [solidroundrect](../api/draw/solidroundrect.md#示例代码) [pulse.cpp](pulse.cpp)

:::

## 动画与变换

:::{container} samples

- <a href="../_static/examples/windmill.mp4"><img loading="lazy" src="../_static/examples/windmill.webp" alt="蓝色支杆顶端的红黄风叶绕同一个轴心旋转"></a>

  **迎风转动的纸风车**

  在离屏图像上画好四片风叶，每帧只更新旋转角。

  [putimage_rotatezoom](../api/img/putimage_rotatezoom.md#示例代码) [windmill.cpp](windmill.cpp)

- <a href="../_static/examples/petals.mp4"><img loading="lazy" src="../_static/examples/petals.webp" alt="十二片薄荷绿花瓣绕黄色花心顺时针旋转"></a>

  **旋转的花瓣**

  把原点移到花心，每转过 30° 画一片花瓣。

  [ege_transform_rotate](../api/draw/ege_transform_rotate.md#示例代码) [petals.cpp](petals.cpp)

- <a href="../_static/examples/trails.mp4"><img loading="lazy" src="../_static/examples/trails.webp" alt="青色和橙色光点沿交叉曲线往复运动，身后留有逐渐变暗的轨迹"></a>

  **交错的光轨**

  保留上一帧，让两颗光点身后的轨迹逐渐消散。

  [imagefilter_blurring](../api/img/imagefilter_blurring.md#示例代码) [trails.cpp](trails.cpp)

:::

## 曲线与色彩

:::{container} samples

- <a href="../_static/examples/leaves.webp"><img loading="lazy" src="../_static/examples/leaves.webp" alt="从浅绿到深绿的三对叶片，沿竖直中线左右对称"></a>

  **镜像叶片**

  用两条贝塞尔曲线围成叶片，左右翻转后重复填充。

  [ege_fillpath](../api/draw/ege_fillpath.md#示例代码) [leaves.cpp](leaves.cpp)

- <a href="../_static/examples/waves.webp"><img loading="lazy" src="../_static/examples/waves.webp" alt="浅绿色底上三条平行的波浪线，从上至下依次为青绿、蓝色和深蓝色"></a>

  **连续的波纹**

  让两段曲线共用一个端点，平滑连接波峰和波谷。

  [ege_bezier](../api/draw/ege_bezier.md#示例代码) [waves.cpp](waves.cpp)

- <a href="../_static/examples/dusk.webp"><img loading="lazy" src="../_static/examples/dusk.webp" alt="蓝紫色的天空向下渐变为淡橙色，圆月和三颗星悬在山丘上方"></a>

  **暮色山丘**

  纵向渐变画天空，切回纯色后画月亮和山丘。

  [ege_setpattern_lineargradient](../api/draw/ege_setpattern_lineargradient.md#示例代码) [dusk.cpp](dusk.cpp)

:::

(image-examples)=
## 图像处理

:::{container} samples

- <a href="../_static/examples/filters.webp"><img loading="lazy" src="../_static/examples/filters.webp" alt="鹦鹉照片从上到下依次显示原图、模糊和马赛克"></a>

  **照片模糊与马赛克**

  下载配套照片，比较邻域模糊和分块取色的效果。

  [示例代码](filters.md) [filters.cpp](filters.cpp) [照片](lorikeet.jpg)

- <a href="../_static/examples/stamps.webp"><img loading="lazy" src="../_static/examples/stamps.webp" alt="左边保留深蓝底，中间去掉深蓝底，右侧的黄色圆还透出绿色横条"></a>

  **透明色与半透明**

  在同一条横线上贴三次图，对比哪些像素会透出底色。

  [putimage_transparent](../api/img/putimage_transparent.md#示例代码) [stamps.cpp](stamps.cpp)

- <a href="../_static/examples/opacity.webp"><img loading="lazy" src="../_static/examples/opacity.webp" alt="三个相同的橙色圆被蓝色矩形部分遮住，蓝色由左到右逐渐加深"></a>

  **三档透明度**

  保持图形和底色不变，只改变蓝色矩形的不透明度。

  [putimage_alphablend](../api/img/putimage_alphablend.md#示例代码) [opacity.cpp](opacity.cpp)

- <a href="../_static/examples/tiles.webp"><img loading="lazy" src="../_static/examples/tiles.webp" alt="蓝黄同心圆弧和青绿色扇形在浅色画布上重复五列三行"></a>

  **几何拼花**

  把三个圆的局部做成纹理，用一个矩形铺满画布。

  [ege_setpattern_texture](../api/draw/ege_setpattern_texture.md#示例代码) [tiles.cpp](tiles.cpp)

- <a href="../_static/examples/crop.webp"><img loading="lazy" src="../_static/examples/crop.webp" alt="左侧橙子上的方框圈出叶片和高光，右侧将框内画面放大两倍"></a>

  **放大橙子的一角**

  先画出原图，再把框选的部分放大两倍。

  [ege_drawimage](../api/draw/ege_drawimage.md#示例代码) [crop.cpp](crop.cpp)

- <a href="../_static/examples/grayscale.webp"><img loading="lazy" src="../_static/examples/grayscale.webp" alt="左侧色块由蓝、黄、绿、红四色组成，右侧用不同深浅的灰色呈现，中央的白圆保持不变"></a>

  **彩色与灰度**

  逐个像素转换为灰度，比较黄色和蓝色的明暗。

  [getbuffer](../api/img/getbuffer.md#示例代码) [grayscale.cpp](grayscale.cpp)

- <a href="../_static/examples/reflection.webp"><img loading="lazy" src="../_static/examples/reflection.webp" alt="橙红色的太阳落在水面，水下的半圆逐渐融入深蓝色"></a>

  **落日倒影**

  让深蓝色水层从上到下逐行加深，盖住部分倒影。

  [putimage_withalpha](../api/img/putimage_withalpha.md#示例代码) [reflection.cpp](reflection.cpp)

- <a href="../_static/examples/berry.webp"><img loading="lazy" src="../_static/examples/berry.webp" alt="粉橙色底上，一颗由红色、绿色和黄色像素组成的草莓"></a>

  **像素草莓**

  用四种颜色绘制 9 × 12 像素的草莓，放大后查看细节。

  [putpixel](../api/draw/putpixel.md#示例代码) [berry.cpp](berry.cpp)

- <a href="../_static/examples/mask.webp"><img loading="lazy" src="../_static/examples/mask.webp" alt="从左到右是方形帆船图、黑底白圆掩码和圆形舷窗里的帆船"></a>

  **圆形舷窗**

  用黑白掩码决定帆船图的哪些部分能透出来。

  [putimage_alphafilter](../api/img/putimage_alphafilter.md#示例代码) [mask.cpp](mask.cpp)

- <a href="../_static/examples/slices.webp"><img loading="lazy" src="../_static/examples/slices.webp" alt="三个彩色圆被分为六条等宽的竖条，相邻两条上下错开"></a>

  **切片拼图**

  把同一张图分六次截取，再将相邻的竖条上下错开。

  [getimage](../api/img/getimage.md#示例代码) [slices.cpp](slices.cpp)

:::

## 坐标与布局

:::{container} samples

- <a href="../_static/examples/kite.webp"><img loading="lazy" src="../_static/examples/kite.webp" alt="黄红两色的四边形风筝，尾线从下角向左延伸"></a>

  **双色风筝**

  对比自动闭合的多边形和首尾分开的折线。

  [polygon](../api/draw/polygon.md#示例代码) [kite.cpp](kite.cpp)

- <a href="../_static/examples/windows.webp"><img loading="lazy" src="../_static/examples/windows.webp" alt="三扇竖直的窗内，太阳从左移到右，蓝色山坡逐渐升高"></a>

  **三扇小窗**

  在三个局部坐标系里画圆，把越界的部分裁掉。

  [setviewport](../api/env/setviewport.md#示例代码) [windows.cpp](windows.cpp)

:::

## 教程配套

:::{container} samples

- <a href="../_static/examples/main.webp"><img class="white-canvas" loading="lazy" src="../_static/examples/main.webp" alt="白色画布中央的蓝色圆"></a>

  **第一个图形**

  创建窗口，设置白色背景，在画布中央画一个蓝色实心圆。

  [快速开始](../intro/index.md) [main.cpp](../intro/main.cpp)

- <a href="../_static/examples/t11.webp"><img loading="lazy" src="../_static/examples/t11.webp" alt="浅蓝色画布上四个橙色圆，黑色底图的可见程度不同"></a>

  **四种贴图效果**

  用同一张图比较原样贴图、半透明、透明色和两者的组合。

  [第 11 课](../tutorial/11.md) [t11.cpp](../tutorial/t11.cpp)

- <a href="../_static/examples/t19.webp"><img loading="lazy" src="../_static/examples/t19.webp" alt="左边是红蓝渐变，右边是沿色相环绘制的彩虹"></a>

  **渐变与彩虹**

  左侧逐行混合红色和蓝色，右侧每行将色相增加 1°。

  [第 19 课](../tutorial/19.md) [t19.cpp](../tutorial/t19.cpp)

- <a href="../_static/examples/t22.mp4"><img loading="lazy" src="../_static/examples/t22.webp" alt="蓝色小球向右移动，到达边界后回到左侧"></a>

  **让小球动起来**

  在[第 21 课的空循环](../tutorial/21.md)里加入绘图和位置更新，观察小球向右移动。

  [第 22 课](../tutorial/22.md) [t22.cpp](../tutorial/t22.cpp)

- <a href="../_static/examples/t50.mp4"><img loading="lazy" src="../_static/examples/t50.webp" alt="多个色彩不同的圆在窗口中移动"></a>

  **派生小球控件**

  继承 `egeControlBase`，让每个控件更新自己的位置并绘制小球。

  [t50.cpp](../tutorial/t50.cpp)

- <a href="../_static/examples/t51.mp4"><img loading="lazy" src="../_static/examples/t51.webp" alt="多层半透明容器内的小球交叠移动"></a>

  **嵌套控件**

  把小球放进不同的父控件，观察父子控件的移动和叠加。

  [t51.cpp](../tutorial/t51.cpp)

:::

## 算法可视化

下面的程序来自 SDK 的 `demo/` 目录。操作说明中的按键用于编译后运行的程序。

:::{container} samples

- <a href="../_static/examples/graph_astar_pathfinding.mp4"><img class="dark-canvas align-left" loading="lazy" src="../_static/examples/graph_astar_pathfinding.webp" alt="蓝紫色的搜索区域从左侧起点向右侧目标扩展"></a>

  **A\* 寻路**

  按 G 生成迷宫，按空格逐步搜索。观察待访问区域如何绕过障碍物。

  [graph_astar_pathfinding.cpp](../../demo/graph_astar_pathfinding.cpp)

- <a href="../_static/examples/graph_sort_visualization.mp4"><img class="black-canvas align-left" loading="lazy" src="../_static/examples/graph_sort_visualization.webp" alt="浅蓝色竖柱按高度重排，红黄两色标出操作位置"></a>

  **排序过程**

  按 N 切换算法，按 S 开始排序。彩色柱标记当前操作的位置。

  [graph_sort_visualization.cpp](../../demo/graph_sort_visualization.cpp)

- <a href="../_static/examples/graph_kmeans.mp4"><img class="dark-canvas align-left" loading="lazy" src="../_static/examples/graph_kmeans.webp" alt="灰色样本点按离中心的距离分为不同颜色的点簇"></a>

  **K 均值聚类**

  按 A 自动迭代，观察每个点所属的簇和各簇中心如何变化。

  [graph_kmeans.cpp](../../demo/graph_kmeans.cpp)

- <a href="../_static/examples/graph_boids.mp4"><img class="dark-canvas align-left" loading="lazy" src="../_static/examples/graph_boids.webp" alt="蓝色三角形分成几群，随相邻个体改变移动方向"></a>

  **群体运动**

  观察个体如何保持间距并调整朝向。按 T 切换轨迹，按 P 切换捕食者。

  [graph_boids.cpp](../../demo/graph_boids.cpp)

- <a href="../_static/examples/graph_game_of_life.webp"><img loading="lazy" src="../_static/examples/graph_game_of_life.webp" alt="深色网格上的绿色细胞形成一簇簇图案"></a>

  **生命游戏**

  按 9 生成随机分布，按空格开始或暂停。观察哪些细胞能在下一代存活。

  [graph_game_of_life.cpp](../../demo/graph_game_of_life.cpp)

:::

(function-examples)=
## 数学函数、分形与几何

:::{container} samples

- <a href="../_static/examples/functions.webp"><img loading="lazy" src="../_static/examples/functions.webp" alt="蓝色正弦曲线与红色抛物线相交"></a>

  **正弦曲线与三维波纹**

  按上下方向键调节振幅，按空格键切换曲线和曲面。

  [示例代码](functions.md) [functions.cpp](functions.cpp)

- <a href="../_static/examples/graph_function_visualization.webp"><img class="black-canvas" loading="lazy" src="../_static/examples/graph_function_visualization.webp" alt="直角坐标系中的黄色六瓣玫瑰线"></a>

  **隐函数曲线**

  按空格切换正弦波、抛物线和玫瑰线等图像，用加减键调节采样数量。

  [graph_function_visualization.cpp](../../demo/graph_function_visualization.cpp)

- <a href="../_static/examples/graph_julia.webp"><img class="landscape" loading="lazy" src="../_static/examples/graph_julia.webp" alt="渐变色背景上，一条边界复杂的分形从下向上延伸"></a>

  **Julia 集**

  每轮换一组复数参数与配色，比较分形边界的不同形状。

  [graph_julia.cpp](../../demo/graph_julia.cpp)

- <a href="../_static/examples/graph_mandelbrot.webp"><img class="gray-canvas" loading="lazy" src="../_static/examples/graph_mandelbrot.webp" alt="蓝色亮边围绕心形主体和大小不同的圆形分支"></a>

  **Mandelbrot 集**

  按住鼠标左键拖出矩形，放大观察边界。单击右键恢复原图。

  [graph_mandelbrot.cpp](../../demo/graph_mandelbrot.cpp)

- <a href="../_static/examples/graph_triangle.webp"><img class="black-canvas" loading="lazy" src="../_static/examples/graph_triangle.webp" alt="黑色画布上几片交叠的渐变三角形"></a>

  **渐变三角形**

  移动顶点并改变顶点颜色，让三角形的形状和内部色彩一起变化。

  [graph_triangle.cpp](../../demo/graph_triangle.cpp)

- <a href="../_static/examples/graph_5star.mp4"><img class="black-canvas" loading="lazy" src="../_static/examples/graph_5star.webp" alt="带浅色轮廓的蓝色五角星绕中心旋转"></a>

  **旋转五角星**

  按固定角度依次求出五个顶点，逐帧改变起始角度。

  [graph_5star.cpp](../../demo/graph_5star.cpp)

- <a href="../_static/examples/graph_clock.mp4"><img class="black-canvas" loading="lazy" src="../_static/examples/graph_clock.webp" alt="灰色表盘上的秒针移动，底部显示日期和时间"></a>

  **指针时钟**

  根据本地时间计算三根指针的方向，对照表盘下方的数字时间。

  [graph_clock.cpp](../../demo/graph_clock.cpp)

- <a href="../_static/examples/graph_lines.webp"><img class="gray-canvas landscape" loading="lazy" src="../_static/examples/graph_lines.webp" alt="密集的白色线段在黑色背景上形成弯曲的带状图案"></a>

  **变幻线条**

  保存前几帧的端点位置，让一系列线段形成不断变化的曲面。

  [graph_lines.cpp](../../demo/graph_lines.cpp)

:::

## 图像与特效

:::{container} samples

- <a href="../_static/examples/graph_alpha.webp"><img class="white-canvas" loading="lazy" src="../_static/examples/graph_alpha.webp" alt="白底蓝色矩形上叠着红色虚线和绿色圆圈"></a>

  **透明图层**

  在透明图层上画虚线和圆，再用 `putimage_withalpha` 叠到蓝色矩形上。

  [graph_alpha.cpp](../../demo/graph_alpha.cpp)

- <a href="../_static/examples/graph_new_drawimage.webp"><img class="white-canvas" loading="lazy" src="../_static/examples/graph_new_drawimage.webp" alt="蓝白条纹背景上的四个黄色三角形，尺寸和朝向各不相同"></a>

  **变换和还原**

  用 `ege_drawimage` 画出原图、拉伸和旋转的结果，再恢复原坐标系。

  [graph_new_drawimage.cpp](../../demo/graph_new_drawimage.cpp)

- <a href="../_static/examples/graph_rotatetransparent.webp"><img class="white-canvas" loading="lazy" src="../_static/examples/graph_rotatetransparent.webp" alt="黄色三角形旋转后覆盖在黑色区域上"></a>

  **透明旋转**

  将白色设为透明色，再把三角形旋转 45° 并放大。

  [graph_rotatetransparent.cpp](../../demo/graph_rotatetransparent.cpp)

- <a href="../_static/examples/graph_getimage.webp"><img class="white-canvas" loading="lazy" src="../_static/examples/graph_getimage.webp" alt="原始 PNG、JPG 和放大后的 PNG，底部显示缺失文件的提示"></a>

  **读取图片**

  把两张图片放到运行目录。最后一次故意读取缺失的 `getimage1.png`，用来演示错误处理。

  [graph_getimage.cpp](../../demo/graph_getimage.cpp) [PNG](../../demo/getimage.png) [JPG](../../demo/getimage.jpg)

- <a href="../_static/examples/graph_wave_net.webp"><img class="gray-canvas" loading="lazy" src="../_static/examples/graph_wave_net.webp" alt="鼠标拖动后，网格以拖动位置为中心发生形变"></a>

  **弹性网格**

  拖动网格再松开，观察形变怎样从受力点传向周围。

  [graph_wave_net.cpp](../../demo/graph_wave_net.cpp)

- <a href="../_static/examples/graph_catharine.webp"><img class="black-canvas" loading="lazy" src="../_static/examples/graph_catharine.webp" alt="不同颜色的烟花粒子在黑色背景上向外散开"></a>

  **烟花粒子**

  给粒子不同的初速度，逐帧增加向下的速度，模拟烟花散开和下落。

  [graph_catharine.cpp](../../demo/graph_catharine.cpp)

:::

## 鼠标与键盘

:::{container} samples

- <a href="../_static/examples/t15.webp"><img loading="lazy" src="../_static/examples/t15.webp" alt="十字线交点标出坐标，橙色圆点表示鼠标按键被按下"></a>

  **读取鼠标状态**

  移动鼠标或按下按键，查看最近一条消息的坐标、按键和滚轮状态。

  [第 15 课](../tutorial/15.md) [t15.cpp](../tutorial/t15.cpp)

- <a href="../_static/examples/test_doubleclick.webp"><img class="white-canvas" loading="lazy" src="../_static/examples/test_doubleclick.webp" alt="五个按键图标下方分别显示单击和双击次数"></a>

  **单击与双击**

  分别按下鼠标左键、中键和右键，查看对应按键的事件计数。

  [test_doubleclick.cpp](../../demo/test_doubleclick.cpp)

- <a href="../_static/examples/test_input_demo.webp"><img class="black-canvas" loading="lazy" src="../_static/examples/test_input_demo.webp" alt="窗口中逐行显示键盘输入的英文字符"></a>

  **键盘字符输入**

  运行时传入 `--utf-8` 或 `--utf-16`，比较字符消息的读取方式。

  [test_input_demo.cpp](../../demo/test_input_demo.cpp)

- <a href="../_static/examples/graph_mouseball.webp"><img class="black-canvas" loading="lazy" src="../_static/examples/graph_mouseball.webp" alt="黑色画布上分布着不同颜色的小球"></a>

  **拖放小球**

  按住小球拖动，松开鼠标，比较不同方向和速度对运动轨迹的影响。

  [graph_mouseball.cpp](../../demo/graph_mouseball.cpp)

- <a href="../_static/examples/graph_ball.mp4"><img class="black-canvas" loading="lazy" src="../_static/examples/graph_ball.webp" alt="大小不同的彩色小球在窗口边缘反弹"></a>

  **弹跳小球**

  每个圆都有自己的半径、速度和方向。碰到边界后，反转对应的速度分量。

  [graph_ball.cpp](../../demo/graph_ball.cpp)

- <a href="../_static/examples/graph_arrow.webp"><img class="black-canvas" loading="lazy" src="../_static/examples/graph_arrow.webp" alt="从左上方向右下方延伸的细线和粉色三角箭头"></a>

  **绘制箭头**

  用直线连接起点和终点，按线段方向计算箭头三角形的另外两个顶点。

  [graph_arrow.cpp](../../demo/graph_arrow.cpp)

:::

(rendering-examples)=
## 三维绘图

:::{container} samples

- <a href="../_static/examples/cornell.webp"><img loading="lazy" src="../_static/examples/cornell.webp" alt="康奈尔盒中金属球的反射与球面网格的对照"></a>

  **康奈尔盒的光线追踪**

  按左右方向键切换网格和渲染结果，按空格键对照。

  [示例代码](cornell.md) [cornell.cpp](cornell.cpp)

- <a href="../_static/examples/game_cube_runner.webp"><img class="black-canvas" loading="lazy" src="../_static/examples/game_cube_runner.webp" alt="透视隧道内分布着绿色和黄色的方块"></a>

  **隧道跑酷**

  用软件光栅化绘制 3D 隧道。按左右方向键或 A、D 键转向，避开障碍。按 P 暂停。

  [game_cube_runner.cpp](../../demo/game_cube_runner.cpp)

- <a href="../_static/examples/columns.webp"><img loading="lazy" src="../_static/examples/columns.webp" alt="沿同一底边排列的五根立体柱，最高的第四根为橙色"></a>

  **立体柱形图**

  让五根柱子共用一条基线，标出最高的一根。

  [bar3d](../api/draw/bar3d.md#示例代码) [columns.cpp](columns.cpp)

:::

(game-examples)=
## 游戏与文字

:::{container} samples

- <a href="../_static/examples/game_tetris.webp"><img class="gray-canvas" loading="lazy" src="../_static/examples/game_tetris.webp" alt="方块在右边的游戏区下落，左侧显示预览"></a>

  **方块消行**

  用方向键移动和旋转方块，观察一个方块落定后下一个方块怎样出现。

  [game_tetris.cpp](../../demo/game_tetris.cpp)

- <a href="../_static/examples/game_gomoku.webp"><img loading="lazy" src="../_static/examples/game_gomoku.webp" alt="木色棋盘中央交错排列着黑白棋子"></a>

  **五子棋**

  单击交叉点落子。按 M 切换对弈模式，查看黑白双方的落子顺序。

  [game_gomoku.cpp](../../demo/game_gomoku.cpp)

- <a href="../_static/examples/game_snake.webp"><img loading="lazy" src="../_static/examples/game_snake.webp" alt="绿色蛇身和红色食物位于灰色网格的不同位置"></a>

  **贪吃蛇**

  用 W、A、S、D 键转向。吃到红色食物后，蛇身会逐渐变长。

  [game_snake.cpp](../../demo/game_snake.cpp)

- <a href="../_static/examples/game_type.webp"><img class="black-canvas" loading="lazy" src="../_static/examples/game_type.webp" alt="白色小写字母从不同的横坐标向下移动"></a>

  **接住字母**

  按下对应字母键，消除正在下落的字母。

  [game_type.cpp](../../demo/game_type.cpp)

- <a href="../_static/examples/test_setviewport.webp"><img class="black-canvas" loading="lazy" src="../_static/examples/test_setviewport.webp" alt="只有进入画面中间视口的文字才会显示"></a>

  **滚动字幕**

  用 `setviewport` 限定文字可见的区域，让字幕从右向左穿过窗口。

  [test_setviewport.cpp](../../demo/test_setviewport.cpp)

:::

## 运行条件

- **快速闪烁警告**　<a href="../_static/examples/graph_light_pollution.webp">静态截图</a>来自 [graph_light_pollution.cpp](../../demo/graph_light_pollution.cpp)。程序运行时会快速闪烁，页面仅提供静帧。
- [graph_rotateimage.cpp](../../demo/graph_rotateimage.cpp) 从 Windows 资源读取标志图，请在 SDK 中连同 `egelogo.rc` 构建。无需外部图片的旋转示例见[纸风车](../api/img/putimage_rotatezoom.md#示例代码)。
- [test_main.cpp](../../demo/test_main.cpp) 和 [test_multiplesys_edit.cpp](../../demo/test_multiplesys_edit.cpp) 使用 Windows 原生编辑框 [sys_edit](../api/edit/sys_edit.md)。
- [test_demo.cpp](../../demo/test_demo.cpp) 是早期的编程教学程序。在 macOS 上，菜单文字可能无法显示。
- `graph_star.cpp` 是 Windows 屏幕保护程序。SDK 中的 `camera_base.cpp` 和 `camera_wave.cpp` 需要启用摄像头支持、安装 ccap 并允许程序访问摄像头。
- 本页的运行画面取自 macOS。字体、抗锯齿和透明度效果可能随平台变化。

## 历史作品

以下链接指向 SourceForge，需要联网下载。

- [五角星动画](http://sourceforge.net/projects/tcgraphics/files/demo/ege5star.7z/download)
- [星空屏保动画](http://sourceforge.net/projects/tcgraphics/files/demo/egestar.7z/download)
- [鼠标弹球动画](http://sourceforge.net/projects/tcgraphics/files/demo/egemouseball.7z/download)
- [变幻线屏保](http://sourceforge.net/projects/tcgraphics/files/demo/egelines.7z/download)
- [彩色三角形屏保](http://sourceforge.net/projects/tcgraphics/files/demo/egetriangle.7z/download)
- [时钟（带抗锯齿演示）](http://sourceforge.net/projects/tcgraphics/files/demo/egeclock.rar/download)
- [烟花特效](http://sourceforge.net/projects/tcgraphics/files/demo/egecatharine.zip/download)
- [弹球1](http://sourceforge.net/projects/tcgraphics/files/demo/egeball.7z/download)
- [弹球2（抗锯齿版本）](http://sourceforge.net/projects/tcgraphics/files/demo/egeball2.7z/download)
- [碧波荡漾](http://sourceforge.net/projects/tcgraphics/files/demo/wave.tar.gz/download)
- [俄罗斯方块](http://sourceforge.net/projects/tcgraphics/files/demo/tetris.tar.gz/download)
- [中国象棋](http://sourceforge.net/projects/tcgraphics/files/demo/cchess.7z/download)
