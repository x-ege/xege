# 图像生命周期

[对应任务](../../CHECKLIST.md#图像生命周期) · [总规划](../../PLAN.md)

## Windows 离屏绘图

[api.target_state](target_state_test.cpp) 在两个离屏目标之间切换，核对视口、画笔、画刷、文字颜色、当前位置与矩阵。用第三张显式图像重绘同一场景，检查当前目标与像素不变。独立采样背景、线条、填充和渐变方向，再整图验算逻辑坐标与快速物理坐标的两行像素。退出前恢复原目标。[查看实测记录](../../WINDOWS.md#绘图目标与分支复测)。

## 开发记录

[`api.image`](image_test.cpp) 使用 `graphics.h` 公开接口和[公共断言](../../common/test_support.h)，按 C++17 构建，Release 下仍执行断言，不调用 `initgraph`，不创建窗口或访问设备。常规样本使用 `ege_test::Image`。显式释放其中一个句柄后将所有者置空，保证每个有效句柄只释放一次。

原有场景已在 macOS arm64 以 Core Graphics 基线和本机 Cairo 探针独立编译、运行通过。新增的两条自定义视口还原用例默认执行，当前均暴露实现偏差，使 `api.image` 返回失败。Cairo 探针只证明该后端在本机的离屏结果，不代表 Linux 实跑。

## 实现方案

从[公开接口](../../../include/ege.zh_CN.h)、[newimage、resize 和 getimage](../../../src/image.cpp)跟到 GDI DIB、[Core Graphics](../../../src/backend/macos/CoreGraphicsRenderTarget.cpp)与 [Cairo](../../../src/backend/linux/CairoRenderTarget.cpp)。每次成功调整尺寸后重新获取缓冲区。不比较成功调整前后的地址关系。句柄、尺寸、缓冲区和调用结果先断言，失败后提前返回，避免继续索引无效数据。

| 步骤 | 检查点 |
| --- | --- |
| 创建默认图、`(0,3)`、`(5,-1)` 和 `(7,3)` | 尺寸分别为 `1×1`、`1×3`、`5×1`、`7×3`。背景色和全部初始像素均为黑色。默认视口为全图且不裁剪 |
| 设置背景 `(19,37,73)`，写入标记，对 `2×2` 图调用 `resize` | 依次变为 `5×4`、`1×3`、相同的 `1×3`。每次返回 `grOk`，背景色保持，全部新像素为背景色，同尺寸调用也清除标记 |
| 对相同初始图调用 `resize_f` | 使用相同尺寸序列，核对尺寸、背景属性和默认视口。只检查调整后显式写入的点，不依赖未写入内容 |
| 分别为 `resize`、`resize_f` 创建 `6×5` 图，设置视口 `(1,1,5,4)`、裁剪开启，再调整为 `8×7` | 先核对自定义视口设置成功。调整后由 `getviewport` 精确核对全图 `(0,0,8,7)`、`clip=0`，失败日志区分接口并列出实际与期望 |
| 每次成功调整后写入末像素 | `getpixel` 与只读 `getbuffer` 均读回同一 ARGB 值，包含单列图像末像素 |
| 对两种调整接口分别请求不可寻址尺寸 | 已确认安全拒绝的原生后端返回非成功值，尺寸、缓冲区地址、背景色、默认视口和全部四个 ARGB 标记不变。随后正常调整到 `3×2` 并写入六个像素成功 |
| 从 `5×4` 坐标色块图的 `(1,1)` 截取 `3×2` 子图 | 返回 `grOk`，目标尺寸正确，六个像素逐一对应。修改副本不影响源图，修改源图不影响副本 |
| 分别先释放源图、先释放副本 | 剩余图像保持全部像素，并可继续写入、读取末像素。另覆盖作用域析构和 `delimage(nullptr)` |

默认尺寸与最小尺寸来自 `newimage` 的公开约定。固定矩阵直接列出期望，不用被测接口生成参考数据。背景统一使用不透明颜色，避免把 GDI 的可见 RGB 与原生后端的预乘 Alpha 格式差异混入尺寸测试。

CPU 写入、调整后的清屏以及失败快照按完整 ARGB 精确比较。子图的 GDI 路径调用 `BitBlt`，其复制结果只核 RGB，不固定未使用的 Alpha 字节。Core Graphics 和 Cairo 子图核完整 ARGB。源图未经过 GDI 复制写入的区域仍精确比较，副本与源图独立性的判断不放宽。

## 失败路径与验收

保留[原生调整失败用例](../../native/ege_raster_image_contract_test.cpp)及其缓冲区地址检查。公共用例对 `resize`、`resize_f` 分别使用 `INT_MAX×INT_MAX`，且仅在能预先拒绝该请求的原生后端执行。

- Core Graphics 的 [`PixelSurface`](../../../src/backend/common/PixelSurface.cpp) 在申请像素数组前检查对象总字节数是否超过 `PTRDIFF_MAX`，该请求会被拒绝。
- Cairo 在申请像素数组前检查行跨度是否超过 `int` 范围，同一请求会被拒绝。
- GDI 的 `newbitmap` 当前没有同等分配前校验，因此不在 Windows 上发出该请求。可控失败注入待补，不用真实内存耗尽代替。

失败返回值只要求不等于 `grOk`，不固定平台错误码。只有确认失败且原尺寸、缓冲区仍有效后才回读旧像素。恢复成功后重新获取缓冲区，写入完整的小矩阵再核对。

[中文公开头](../../../include/ege.zh_CN.h)、[英文公开头](../../../include/ege.h)与 [`resize`](../../../man/api/img/resize.htm)、[`resize_f`](../../../man/api/img/resize_f.htm) 手册均约定调整后视口还原为初始状态。两条自定义视口样本按此约定正常执行，独立创建小图且不读取未定义像素。视口断言失败后仍继续其余场景。

在构建目录按名称或标签复测。

```sh
ctest -C Release -R '^api\.image$' --output-on-failure
ctest -C Release -L '^image$' --output-on-failure
```

### 本地验证

macOS arm64、AppleClang 17 上，Debug、Release 和严格 C++11 的 `api.image` 均在两条自定义视口断言处失败。调整为 `8×7` 后，`resize` 与 `resize_f` 的实际视口仍为 `(1,1,5,4)`、`clip=1`，期望为 `(0,0,8,7)`、`clip=0`。本机 Cairo 探针结果相同。其余断言和 `native.ege_raster_image_contract` 通过。

此前临时把副本首像素期望从 `0xff202012` 改为 `0xff202013`，两种释放顺序都在 `(0,0)` 报告单点差异，恢复后原有样本通过。

2026-12-27，[Windows 原源码和 #403 SDK](../../WINDOWS.md)复现两处视口残留。P0 复测通过，另在该版本核对无效尺寸请求后原缓冲仍可用、后续有效调整成功。Linux 结果见[交接记录](../../HANDOFF.md#已知失败)。可控分配失败与长期泄漏检查仍需单独验收。
