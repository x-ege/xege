# 图形绘制

## 坐标与绘图目标

像素坐标以绘图区左上角为原点。线段的端点覆盖和边缘取整可能随绘图后端和线宽变化。

带可选 `PIMAGE` 参数的绘图函数默认使用当前绘图目标。通过 [settarget](../env/settarget.md) 可切换到离屏图像，传入明确的图像指针则只对该图像绘制。

## 样式设置

| 绘图设置 | 说明 | 最低版本要求 |
| --- | --- | --- |
| [setfillcolor](setfillcolor.md) | 设置当前填充颜色 |  |
| [setcolor](../col/setcolor.md) | 设置当前前景颜色 |  |
| [setlinecolor](../col/setlinecolor.md) | 设置当前线条颜色 | 24.04 |
| [setfillstyle](setfillstyle.md) | 设置当前填充类型 |  |
| [setlinestyle](setlinestyle.md) | 设置当前线形 |  |
| [setlinecap](setlinecap.md) | 设置当前线帽 | 24.04 |
| [setlinejoin](setlinejoin.md) | 设置当前线条连接样式 | 24.04 |
| [setlinewidth](setlinewidth.md) | 设置当前线宽 |  |
| [setwritemode](setwritemode.md) | 设置绘图位操作模式 |  |
| [getfillcolor](getfillcolor.md) | 获取当前填充颜色 |  |
| getfillstyle | 获取当前填充类型（暂不支持） |  |
| [getlinestyle](getlinestyle.md) | 获取当前线形 |  |
| [getlinecap](getlinecap.md) | 获取当前线帽 | 24.04 |
| [getlinejoin](getlinejoin.md) | 获取当前线条连接处样式 | 24.04 |

| 绘图环境 | 说明 | 最低版本要求 |
| --- | --- | --- |
| [getwidth](getwidth.md) | 获取绘图区的宽度 |  |
| [getheight](getheight.md) | 获取绘图区的高度 |  |
| [getx](getx.md) | 获取当前 x 坐标 |  |
| [gety](gety.md) | 获取当前 y 坐标 |  |
| [moverel](moverel.md) | 移动当前点 |  |
| [moveto](moveto.md) | 移动当前点至指定坐标 |  |

## 普通绘图函数

| 像素点 | 说明 | 最低版本要求 |
| --- | --- | --- |
| [getpixel](getpixel.md) | 获取像素点的颜色 |  |
| [putpixel](putpixel.md) | 设置像素点的颜色 |  |
| [putpixel_savealpha](putpixel_savealpha.md) | 设置像素点的颜色（同时保留原有alpha值） | 24.04 |
| [putpixel_withalpha](putpixel_withalpha.md) | 绘制像素点（根据 alpha 进行混合，混合结果保留背景色 alpha） | 20.08 |
| [putpixel_alphablend](putpixel_alphablend.md) | 绘制像素点（根据 alpha 进行混合） | 24.04 |
| [putpixels](putpixels.md) | 绘制多个像素点 |  |

| 弧 | 说明 | 最低版本要求 |
| --- | --- | --- |
| [arc](arc.md) | 绘制圆弧 |  |
| [ellipse](ellipse.md) | 绘制椭圆或椭圆弧 |  |

| 直线 | 说明 | 最低版本要求 |
| --- | --- | --- |
| [line](line.md) | 绘制直线 |  |
| [linerel](linerel.md) | 绘制直线 |  |
| [lineto](lineto.md) | 绘制直线 |  |
| [drawlines](drawlines.md) | 绘制多条不连续线段 |  |

| 折线 | 说明 | 最低版本要求 |
| --- | --- | --- |
| [polyline](polyline.md) | 绘制折线 | 24.04 |
| [drawpoly](drawpoly.md) | 绘制折线或多边形边框 |  |

| 曲线 | 说明 | 最低版本要求 |
| --- | --- | --- |
| [drawbezier](drawbezier.md) | 绘制贝塞尔曲线 |  |

| 矩形 | 说明 | 最低版本要求 |
| --- | --- | --- |
| [rectangle](rectangle.md) | 绘制矩形边框 |  |
| [fillrect](fillrect.md) | 绘制填充矩形(有边框) | 24.04 |
| [solidrect](solidrect.md) | 绘制填充矩形(无边框) | 24.04 |
| [bar](bar.md) | 绘制填充矩形(无边框) |  |
| [bar3d](bar3d.md) | 绘制三维填充矩形(有边框) |  |

| 多边形 | 说明 | 最低版本要求 |
| --- | --- | --- |
| [drawpoly](drawpoly.md) | 绘制折线或多边形边框 |  |
| [polygon](polygon.md) | 绘制多边形边框 | 24.04 |
| [fillpoly](fillpoly.md) | 绘制填充多边形(有边框) |  |
| [solidpoly](solidpoly.md) | 绘制填充多边形(无边框) | 24.04 |
| [fillpoly_gradient](fillpoly_gradient.md) | 绘制渐变填充多边形 |  |

| 椭圆 | 说明 | 最低版本要求 |
| --- | --- | --- |
| [circle](circle.md) | 绘制圆 |  |
| [ellipse](ellipse.md) | 绘制椭圆或椭圆弧 |  |
| [fillcircle](fillcircle.md) | 绘制填充圆(有边框) | 24.04 |
| [fillellipse](fillellipse.md) | 绘制填充椭圆(有边框) |  |
| [solidcircle](solidcircle.md) | 绘制填充圆(无边框) | 24.04 |
| [solidellipse](solidellipse.md) | 绘制填充椭圆(无边框) |  |

| 饼形/扇形 | 说明 | 最低版本要求 |
| --- | --- | --- |
| [pie](pie.md) | 绘制饼形边框 | 24.04 |
| [fillpie](fillpie.md) | 绘制填充饼形(有边框) | 24.04 |
| [solidpie](solidpie.md) | 绘制填充饼形(无边框) | 24.04 |
| [sector](sector.md) | 绘制填充椭圆扇形(有边框) |  |
| [pieslice](pieslice.md) | 绘制填充圆扇形(有边框) |  |

| 圆角矩形 | 说明 | 最低版本要求 |
| --- | --- | --- |
| [roundrect](roundrect.md) | 绘制圆角矩形边框 | 24.04 |
| [fillroundrect](fillroundrect.md) | 绘制填充圆角矩形(有边框) | 24.04 |
| [solidroundrect](solidroundrect.md) | 绘制填充圆角矩形(无边框) | 24.04 |

| 区域填充 | 说明 | 最低版本要求 |
| --- | --- | --- |
| [floodfill](floodfill.md) | 指定边界色填充区域 |  |
| [floodfillsurface](floodfillsurface.md) | 指定区域色填充区域 |  |

## 高级绘图函数(图形可设置透明度、抗锯齿，填充图形无边框)

| 图形设置 | 说明 | 最低版本要求 |
| --- | --- | --- |
| [ege_enable_aa](ege_enable_aa.md) | 抗锯齿设置 |  |

| 线框图形 | 说明 | 最低版本要求 |
| --- | --- | --- |
| [ege_line](ege_line.md) | 绘制线 |  |
| [ege_rectangle](ege_rectangle.md) | 绘制矩形线框 |  |
| [ege_roundrect](ege_roundrect.md) | 绘制圆角矩形线框 | 24.04 |
| [ege_arc](ege_arc.md) | 绘制圆弧 |  |
| [ege_circle](ege_circle.md) | 绘制圆线框 | 24.04 |
| [ege_ellipse](ege_ellipse.md) | 绘制椭圆线框 |  |
| [ege_pie](ege_pie.md) | 绘制扇形线框 |  |
| [ege_drawpoly](ege_drawpoly.md) | 绘制多边形线框 |  |
| [ege_bezier](ege_bezier.md) | 绘制贝塞尔曲线 |  |
| [ege_drawcurve](ege_drawcurve.md) | 绘制基数样条曲线 |  |
| [ege_drawclosedcurve](ege_drawclosedcurve.md) | 绘制闭合基数样条曲线 | 24.04 |
| [ege_drawpath](ege_drawpath.md) | 绘制路径 | 24.04 |

| 填充图形 | 说明 | 最低版本要求 |
| --- | --- | --- |
| [ege_fillrect](ege_fillrect.md) | 绘制填充矩形 |  |
| [ege_fillroundrect](ege_fillroundrect.md) | 绘制填充圆角矩形 | 24.04 |
| [ege_fillcircle](ege_fillcircle.md) | 绘制填充圆 | 24.04 |
| [ege_fillpie](ege_fillpie.md) | 绘制填充扇形 |  |
| [ege_fillpoly](ege_fillpoly.md) | 绘制填充多边形 |  |
| [ege_fillellipse](ege_fillellipse.md) | 绘制填充椭圆 |  |
| [ege_fillclosedcurve](ege_fillclosedcurve.md) | 绘制填充的闭合基数样条曲线 | 24.04 |
| [ege_fillpath](ege_fillpath.md) | 绘制填充路径 | 24.04 |
| [ege_drawimage](ege_drawimage.md) | (alpha混合)绘制图像 | 24.04 |

| 坐标变换 | 说明 | 最低版本要求 |
| --- | --- | --- |
| ege_transform_matrix 结构体 | 坐标变换矩阵 | 24.04 |
| [ege_transform_rotate](ege_transform_rotate.md) | 旋转坐标变换 | 24.04 |
| [ege_transform_translate](ege_transform_translate.md) | 平移坐标变换 | 24.04 |
| [ege_transform_scale](ege_transform_scale.md) | 缩放坐标变换 | 24.04 |
| [ege_transform_reset](ege_transform_reset.md) | 重置（清除）所有坐标变换 | 24.04 |
| [ege_transform_calc](ege_transform_calc.md) | 对一个点进行坐标变换 | 24.04 |
| [ege_get_transform](ege_get_transform.md) | 获取现有坐标变换矩阵 | 24.04 |
| [ege_set_transform](ege_set_transform.md) | 设置坐标变换矩阵 | 24.04 |

| 填充模式 | 说明 | 最低版本要求 |
| --- | --- | --- |
| [ege_setpattern_none](ege_setpattern_none.md) | 设置为默认填充模式 |  |
| [ege_setpattern_lineargradient](ege_setpattern_lineargradient.md) | 设置为线性渐变填充模式 |  |
| [ege_setpattern_ellipsegradient](ege_setpattern_ellipsegradient.md) | 设置为椭圆渐变填充模式 |  |
| [ege_setpattern_texture](ege_setpattern_texture.md) | 设置为纹理填充模式 |  |
| [ege_setpattern_pathgradient](ege_setpattern_pathgradient.md) | 设置为路径渐变填充模式 |  |

| 纹理 | 说明 | 最低版本要求 |
| --- | --- | --- |
| [ege_gentexture](ege_gentexture.md) | 生成纹理 |  |
| [ege_puttexture](ege_puttexture.md) | 绘制纹理 |  |

| 类型 | 说明 | 最低版本要求 |
| --- | --- | --- |
| [ege_point 结构体](ege_point.md) | 点 |  |
| [ege_rect 结构体](ege_rect.md) | 矩形区域 |  |
| [ege_colpoint 结构体](ege_colpoint.md) | 颜色点 |  |

| 路径 | 说明 | 最低版本要求 |
| --- | --- | --- |
| [ege_path 类](ege_path.md) | 路径 | 24.04 |
| [ege_fillpath](ege_fillpath.md) | 绘制填充路径 | 24.04 |
| [ege_drawpath](ege_drawpath.md) | 绘制路径 | 24.04 |
| [ege_path_create](ege_path_create.md) | 创建路径 | 24.04 |
| [ege_path_createfrom](ege_path_createfrom.md) | 从控制点数据中创建路径 | 24.04 |
| [ege_path_clone](ege_path_clone.md) | 复制路径 | 24.04 |
| [ege_path_destroy](ege_path_destroy.md) | 销毁路径 | 24.04 |
| [ege_path_start](ege_path_start.md) | 在路径中开始新的图形单元 | 24.04 |
| [ege_path_close](ege_path_close.md) | 闭合路径中的当前图形单元 | 24.04 |
| [ege_path_closeall](ege_path_closeall.md) | 闭合路径中所有未闭合的图形单元 | 24.04 |
| [ege_path_setfillmode](ege_path_setfillmode.md) | 设置路径填充模式 | 24.04 |
| [ege_path_reset](ege_path_reset.md) | 重置路径 | 24.04 |
| [ege_path_reverse](ege_path_reverse.md) | 反转路径控制点顺序 | 24.04 |
| [ege_path_widen](ege_path_widen.md) | 扩宽路径 | 24.04 |
| [ege_path_flatten](ege_path_flatten.md) | 将路径曲线段展平为多段直线段 | 24.04 |
| [ege_path_warp](ege_path_warp.md) | 扭曲路径 | 24.04 |
| [ege_path_outline](ege_path_outline.md) | 转变成轮廓线 | 24.04 |
| [ege_path_inpath](ege_path_inpath.md) | 判断点是否在路径填充区域内部 | 24.04 |
| [ege_path_instroke](ege_path_instroke.md) | 判断点是否在路径填充区域内部 | 24.04 |
| [ege_path_lastpoint](ege_path_lastpoint.md) | 获取路径中最后一个图形单元的终点 | 24.04 |
| [ege_path_pointcount](ege_path_pointcount.md) | 获取路径上的控制点个数 | 24.04 |
| [ege_path_getbounds](ege_path_getbounds.md) | 获取路径边界(矩形) | 24.04 |
| [ege_path_getpathpoints](ege_path_getpathpoints.md) | 获取路径上所有控制点的坐标 | 24.04 |
| [ege_path_getpathtypes](ege_path_getpathtypes.md) | 获取路径上所有控制点的类型 | 24.04 |
| [ege_path_transform](ege_path_transform.md) | 对路径进行变换 | 24.04 |
| [ege_path_addpath](ege_path_addpath.md) | 往路径中添加一条路径 | 24.04 |
| [ege_path_addline](ege_path_addline.md) | 往路径中添加一条直线 | 24.04 |
| [ege_path_addarc](ege_path_addarc.md) | 往路径中添加一条弧 | 24.04 |
| [ege_path_addpolyline](ege_path_addpolyline.md) | 往路径中添加一条折线 | 24.04 |
| [ege_path_addbezier](ege_path_addbezier.md) | 往路径中添加一条贝塞尔曲线 | 24.04 |
| [ege_path_addcurve](ege_path_addcurve.md) | 往路径中添加一条曲线 | 24.04 |
| [ege_path_addcircle](ege_path_addcircle.md) | 往路径中添加一个圆形(闭合) | 24.04 |
| [ege_path_addrect](ege_path_addrect.md) | 往路径中添加一个矩形(闭合) | 24.04 |
| [ege_path_addellipse](ege_path_addellipse.md) | 往路径中添加一个椭圆形(闭合) | 24.04 |
| [ege_path_addpie](ege_path_addpie.md) | 往路径中添加一个饼形(闭合) | 24.04 |
| [ege_path_addpolygon](ege_path_addpolygon.md) | 往路径中添加多边形(闭合) | 24.04 |
| [ege_path_addclosedcurve](ege_path_addclosedcurve.md) | 往路径中添加闭合曲线 | 24.04 |
| [ege_path_addtext](ege_path_addtext.md) | 往路径中添加文本(闭合) | 24.04 |

```{toctree}
:hidden:
:glob:

*
```
