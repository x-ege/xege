# 基础图元

[对应任务](../../CHECKLIST.md#基础图元) · [总规划](../../PLAN.md)

## Windows 离屏绘图

[api.classic](classic_test.cpp)、[api.enhanced](enhanced_test.cpp) 和 [api.brush](brush_test.cpp) 复用小画布的颜色采样和保护区检查。贝塞尔只绘制完整的三次曲线段。统一圆角半径最多为短边的一半，分别指定四个半径时按左上起顺时针顺序处理。空画笔只禁止轮廓，填充单独核对。[查看实测记录](../../WINDOWS.md#绘图目标与分支复测)。

### 四点渐变与兼容性

`api.brush` 沿用[仓库教程](../../../demo/tutorial/tutorial.cpp)的三角带顺序。四个点依次为左上 `(8,8)`、左下 `(8,56)`、右上 `(56,8)`、右下 `(56,56)`。同色样本独立要求 `[8,56)×[8,56)` 的 2,304 个像素全部着色，比较整张 `64×64` 图的 RGB，并精确检查区外 ARGB32 哨兵。`brush.actual.png` 和 `brush.reference.png` 保存到该用例的产物目录。参考图按矩形区间生成，不从实现结果反推。

另把四个顶点依次设为红、绿、蓝、白。两片三角形共享左下到右上的对角线。令 `u=(x-8)/48`、`v=(y-8)/48`，内点应满足 `RGB=255×(abs(1-u-v),v,u)`。检查两片三角形及接缝，避开外边缘两像素。仅此 48 像素样本允许一个像素的取样位置差加通道量化误差，即红通道 12、绿蓝通道 7。非零视口 `(12,14,44,46)` 同时切过两片三角形，验证平移后的逻辑坐标、默认绘图目标与裁剪，区外像素完全不变。

[独立诊断 `api.gradient_square`](gradient_square_test.cpp) 按[手册](../../../man/api/draw/fillpoly_gradient.htm)的闭合多边形描述，以左上、右上、右下、左下的周界顺序要求同一个矩形完整着色。它保留真实断言和失败状态，输出 `gradient_square.actual.png`、`gradient_square.reference.png` 及着色、缺失、错色和区外写入数。当前 Windows GDI 在 MSVC、MinGW x64 各三轮均仅着色 1,728 点、缺失 576 点；这些数值是缺陷证据，断言仍要求着色 `48×48`、缺失为零。

这项分歧具有兼容性影响。`8057b409`（2013）的初始实现已按连续三个点组成三角带，`c94c0a8d`（2020）的教程与当前教程一致，当前 GDI 和 CPU 实现仍使用同样的三角带。手册却写明首尾自动连接并描述自交填充。把公开接口直接改成按周界剖分会改变教程的覆盖和颜色插值。本轮不改变接口或算法，正式教程回归与周界诊断分别运行。

`api.brush` 保持默认必测。Windows 诊断需要在测试构建目录显式配置 `-DEGE_ENABLE_DIAGNOSTIC_TESTS=ON`，默认关闭。它带有 `diagnostic` 标签，不加入 `drawing` 通过清单。在仓库根目录可按以下方式分别复跑并生成本地报告。已有测试构建目录时把 `$build` 换成对应路径。

```powershell
$build = 'build/win-gradient-check'
cmake -S . -B $build -DEGE_BUILD_TEST=ON -DEGE_ENABLE_DIAGNOSTIC_TESTS=ON
cmake --build $build --config Release --target ege_api_brush ege_api_gradient_square
ctest --test-dir $build -C Release -R '^api[.]brush$' --no-tests=error --output-on-failure
ctest --test-dir $build -C Release -L '^diagnostic$' --no-tests=error --output-on-failure --output-junit gradient.xml
$diagnosticExit = $LASTEXITCODE
python -B tests/common/ctest_report.py "$build/gradient.xml" --config Release --ctest-exit-code $diagnosticExit --read-labels
```

查看 `$build/gradient.html` 以及构建目录内 `test-artifacts/Release/api.gradient_square/` 下的实际图和参考图。诊断在缺陷仍存在时返回非零。生成报告不会改变这次 CTest 的失败结论。多配置构建的 Debug、Release 等目录互不覆盖，两项测试也各自使用独立产物目录。

## 实现方案

公共入口为 `api.primitives`，源码为 [primitives_test.cpp](primitives_test.cpp)。从[光栅测试](../../native/ege_raster_image_contract_test.cpp)沿用画笔设置与参考场景，只通过 `graphics.h` 调用[基础绘图接口](../../../src/egegapi.cpp)，使用[公共断言](../../common/test_support.h)，不调用 `initgraph`，不申请窗口或设备。

每个几何样本使用独立的 `32×32` 离屏画布，关闭抗锯齿，明确指定 1 像素实线、实心填充和互异的前景、填充、背景色。期望来自线段方向、矩形半开区间、圆和椭圆的中心与半轴以及三角形内外点，不从实现的栅格化结果反推。通过只读 `getbuffer` 读取绘制结果，使 GDI 队列在检查 CPU 像素前完成同步。

| 样本 | 独立断言 |
| --- | --- |
| 横线 `(2, 4) → (12, 4)` 及交换 x、y 的竖线 | 中段 9 个像素连续，线两侧相邻像素保持背景，远端哨兵不变。避开起止端点 |
| `(6, 7, 26, 25)` 分别绘制 `rectangle` 和 `bar` | 空心矩形四边有轮廓且中心保持背景。`bar` 的 `[6,26)×[7,25)` 全部为填充色，区外完全不变 |
| 圆心 `(16, 16)`、半径 8 的圆。中心相同、半轴 `(10, 5)` 的椭圆 | 分别检查 `circle`/`fillcircle`、`ellipse`/`fillellipse`，要求四个方向有轮廓。中心和四个内点按空心或填充区分。包围盒角点与远端保持背景 |
| 三角形 `(4, 4)`、`(24, 4)`、`(14, 24)` | `polygon` 和 `fillpoly` 三条边有轮廓。内点 `(14,10)`、`(14,18)` 区分空心与填充，外点 `(5,23)` 保持背景 |
| 画笔与填充状态变化 | 设置颜色后立即把线宽改为 5，检查中段第 6 至 10 行着色、第 5 和 11 行保持背景，随后恢复宽度 1。`NULL_LINE` 抑制直线和矩形轮廓、保留 `bar` 填充。更换填充色不影响画笔色，恢复实线后正常绘制 |
| 非零视口 `(8,9,24,25)` 裁剪跨界矩形和直线 | `bar(-4,-4,20,7)` 只修改物理区间 `[8,24)×[9,16)`。`line(-4,12,20,12)` 只修改视口内物理第 21 行。所有其他像素保留按坐标设置的 ARGB32 哨兵 |
| `R2_XORPEN` 与原始写入 | 第一次重画直线的 RGB 等于背景与画笔逐位异或且相邻行和同一行的远端不变。第二次恢复整张图的 RGB。恢复 `R2_COPYPEN` 后正常绘制。独立画布上的 `putpixel` 精确写入原色，不受 XOR 模式影响 |

矩形、圆、椭圆和三角形的轮廓检查仅允许指定边中点或四极点附近的 `3×3` 区域内命中画笔 RGB，以覆盖 GDI、Core Graphics 和 Cairo 在曲线边界及描边居中的像素取整差异。内点、实心矩形、裁剪区和远端哨兵不使用该容差。

## 验收

在构建目录中按名称运行公共用例，或用标签一并运行相关原生测试。

```sh
ctest -C Release -R '^api\.primitives$' --output-on-failure
ctest -C Release -L '^primitives$' --output-on-failure
```

稳定内点按可见 RGB 精确检查。GDI 图元可能不写入有效 Alpha，因此对裁剪场景内的绘制位置只比 RGB，对其余每个像素比较完整 ARGB32。原始写入也检查 Alpha。所有后端都运行相同几何样本。

原有 16 种光栅操作、抗锯齿、图案填充和半透明预乘 Alpha 断言保留在原生测试中。边缘视觉效果见[参考图](../../visual/README.md)。当前公共用例不覆盖圆弧、圆角矩形、渐变、路径或文字。

## 本地验证与待办

macOS arm64、Core Graphics 的 Debug、Release 下，`primitives` 标签各 4 项通过。临时将横竖线中段的期望改成另一种颜色后，报告 18 处坐标差异并返回 1。恢复后通过。

本机独立链接的 Cairo 探针在圆、填充圆、椭圆和填充椭圆上共报 22 处失败。[绘图入口](../../../src/egegapi.cpp#L1018)传入包围盒左上角和宽高，[Cairo 后端](../../../src/backend/linux/CairoRenderTarget.cpp#L561)将其当成圆心和半轴，导致轮廓移位、尺寸增大，区外出现改写。其余场景在该探针上通过。

2026-12-27，[Windows GDI](../../WINDOWS.md) 的源码版与两版 SDK 均通过 `api.primitives`，覆盖 MSVC x64、Win32 和 MinGW-w64 x64。Linux Cairo 的失败见[交接记录](../../HANDOFF.md#已知失败)。
