# 图像生命周期

[对应任务](../../CHECKLIST.md#图像生命周期) · [总规划](../../PLAN.md)

## 开发记录

[`api.image`](image_test.cpp) 使用 `graphics.h` 公开接口和[公共断言](../../common/test_support.h)，保持 C++11、Release 下有效，不调用 `initgraph`，不创建窗口或访问设备。常规样本使用 `ege_test::Image`。显式释放其中一个句柄后将所有者置空，保证每个有效句柄只释放一次。

已在 macOS arm64 以 Core Graphics 基线和本机 Cairo 探针独立编译、运行通过。Cairo 探针只证明该后端在本机的离屏结果，不代表 Linux 实跑。

## 实现方案

从[公开接口](../../../include/ege.zh_CN.h)、[newimage、resize 和 getimage](../../../src/image.cpp)跟到 GDI DIB、[Core Graphics](../../../src/backend/macos/CoreGraphicsRenderTarget.cpp)与 [Cairo](../../../src/backend/linux/CairoRenderTarget.cpp)。每次成功调整尺寸后重新获取缓冲区。不比较成功调整前后的地址关系。句柄、尺寸、缓冲区和调用结果先断言，失败后提前返回，避免继续索引无效数据。

| 步骤 | 检查点 |
| --- | --- |
| 创建默认图、`(0,3)`、`(5,-1)` 和 `(7,3)` | 尺寸分别为 `1×1`、`1×3`、`5×1`、`7×3`。背景色和全部初始像素均为黑色。默认视口为全图且不裁剪 |
| 设置背景 `(19,37,73)`，写入标记，对 `2×2` 图调用 `resize` | 依次变为 `5×4`、`1×3`、相同的 `1×3`。每次返回 `grOk`，背景色保持，全部新像素为背景色，同尺寸调用也清除标记 |
| 对相同初始图调用 `resize_f` | 使用相同尺寸序列，核对尺寸、背景属性和默认视口。只检查调整后显式写入的点，不依赖未写入内容 |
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

当前视口验收只覆盖创建时的默认全图无裁剪状态及其随尺寸变化的边界。手册称调整后视口还原，但实现只自动调整原全图且未裁剪的视口。自定义视口的保留或重置存在契约分歧，未将其中一种行为固定为本轮期望。

在构建目录按名称或标签复测。

```sh
ctest -C Release -R '^api\.image$' --output-on-failure
ctest -C Release -L '^image$' --output-on-failure
```

### 本地验证

macOS arm64、AppleClang 17 上，Debug 和 Release 的 `api.image` 与 `native.ege_raster_image_contract` 均通过。严格 C++11 下分别链接 Core Graphics 和本机的 Cairo 探针库，完整用例均通过。

临时把副本首像素期望从 `0xff202012` 改为 `0xff202013`，两种释放顺序都在 `(0,0)` 报告单点差异。恢复期望后通过。Windows、Linux 实跑、长期循环和泄漏检查仍待验收。
