# 图像编解码

[对应任务](../../CHECKLIST.md#图像编解码) · [总规划](../../PLAN.md)

## Windows 离屏绘图

[api.image_io](image_io_test.cpp) 通过[测试资源文件](image_resources.rc)嵌入 [3×1 PNG](fixtures/README.md)。检查宽窄资源名、无缩放时的预乘 ARGB、单轴和双轴缩放、负值和不可表示的尺寸及错误恢复。只给 Windows 测试程序链接该资源。[查看实测记录](../../WINDOWS.md#绘图目标与分支复测)。

## 开发记录

[`api.codec`](codec_test.cpp) 通过 `graphics.h` 和[公共断言](../../common/test_support.h)在离屏图上运行，不创建窗口。现已用[四个独立样本](fixtures/README.md)核对解码、指定尺寸和缩放后色块方位。保留[绘制后保存回读](../../native/ege_raster_image_contract_test.cpp)作为端到端对照。

CMake 把样本复制到 `<构建目录>/test-artifacts/<配置>/api.codec/fixtures/`。CTest 在该配置的 `api.codec/` 下运行，测试只读样本，运行时不依赖生成工具或网络。

保存测试用 `writePixels` 直接填入预乘 PNG 和不透明 BMP 的期望像素，避免依赖文件解码生成源图。先清除工作目录中的同名旧输出，保存失败即停止该场景。成功后核对源图未被改写，并分别回读 `codec-alpha-roundtrip.png` 和 `codec-odd-roundtrip.bmp`。

## 实现方案

按 [`getimage`](../../../man/api/img/getimage.htm)、[`savepng`](../../../man/api/img/savepng.htm)、[`savebmp`](../../../man/api/img/savebmp.htm) 和[公开头文件](../../../include/ege.zh_CN.h)核对返回值、尺寸和像素。[加载路径](../../../src/image_ex.cpp)经 stb 解码、缩放、通道转换和预乘写入图像缓冲区。Windows 可在部分错误时回退到 GDI+。[BMP 输出](../../../src/image.cpp)另查文件结构，避免同库回读掩盖行序或通道错误。

| 样本 | 设计与通过标准 |
| --- | --- |
| PNG | `alpha.png` 为 `3×1` 的透明黑、半透明红和不透明蓝。预乘 ARGB 依次为 `0x00000000`、`0x80800000`、`0xFF0000FF`。开启 Alpha 保存后再读取，三点不变 |
| BMP | `odd.bmp` 为 `3×2`，上行红绿蓝，下行黄品红青。24 位文件每行 9 字节 BGR 和 3 字节填充，先下行后上行。回读六点 RGB 完全相等 |
| GIF | `palette.gif` 为 `3×2` 单帧不透明调色板图，上行蓝红绿，下行绿红蓝，逐点核对 RGB |
| JPEG | `gray.jpg` 为 `8×8` 均匀灰块，中心像素 RGB 各通道与 128 相差不超过 1 |
| 指定尺寸 | JPEG 加载为 `48×32`，中心灰块沿用上述误差。另查 `(0,32)` 得到 `8×32`、`(48,0)` 得到 `48×8`，0 保留该边的原始尺寸 |
| 缩放方位 | BMP 加载为 `48×32`，四角色块内部的 `(4,4)`、`(43,4)`、`(4,27)`、`(43,27)` 依次为红、蓝、黄、青。亮通道至少 192、暗通道至多 64，不限定插值权重 |

保存的 BMP 另按小端字节检查 `BM`、文件长度、DIB 头范围、正宽高、单平面、24 位和 `BI_RGB`。确认像素偏移与长度有效后，按 12 字节行跨度核对两行 BGR 数据。填充值不限，未压缩图的 `biSizeImage` 可为 0 或 24。

## 错误与恢复

缺失路径应返回 `grFileNotFound`。加载零字节文件和只有 PNG 签名的文件时，返回值应为非 `grOk`。用有效 PNG 分别指定负宽和负高时，应返回 `grParamError`。测试在隔离工作目录中重建空文件和损坏文件，创建失败时报告错误并继续其他场景。

每次先加载并逐点核对 `3×1` 的 `alpha.png`，触发错误后用同一句柄加载 `3×2` 的 `odd.bmp`，再核对尺寸、缓冲区及六点 RGB。两张图的尺寸和内容不同，可以识别返回成功却沿用旧像素的情况。错误调用是否保留原图不在本项验收范围内。

Windows 另检查文件名保存的延迟写入失败。每例在测试工作目录创建独立临时文件，仅锁定该文件开头的 4096 字节；允许再次打开，写入失败可延迟到 `fclose`。先用自有缓冲区验证控制流在写入时无错误、关闭时失败，再以 `3×2` 源图分别调用 PNG/BMP 的宽窄文件名入口，要求返回 `grIOerror`，文件仍为空，源像素不变。解锁后向同一文件再次保存，要求成功并回读全部六点 RGB，BMP 还核对文件结构。测试结束时关闭句柄并删除临时文件，不使用设备文件或实际耗尽磁盘。

文件名入口负责关闭自身打开的流，只有编码成功且关闭也成功时才报告 `grOk`；关闭失败返回 `grIOerror`，已有编码错误保持原值。调用方持有的 `FILE*` 入口保持原有关闭与刷新约定。

Windows 的 [`internal.image_memory`](image_memory_test.cpp) 另用内部 `savepngimg` 验证即时写入错误，分别检查保留与省略 Alpha 的 PNG。测试自行打开非缓冲 `FILE*`，先用控制写入确认锁定范围确实拒绝写入，再清除错误标志后保存，要求返回 `grIOerror` 且保留流错误标志、源图不变。保存后检查原始文件句柄仍然开放；解锁、清除错误并定位到开头后，向同一个流重新保存，由测试关闭并用全新图像回读全部六点。实现只读取流错误标志，不关闭或主动刷新外部流。两组测试共用 [Windows 临时文件和范围锁辅助类](locked_save_file.h)，在每条退出路径释放自身资源。

## 验收

在构建目录运行，按 `codec` 标签可同时检查带有该标签的原生用例。

```sh
ctest -C Release -R '^api\.codec$' --output-on-failure
ctest -C Release -L '^codec$' --output-on-failure
```

每次加载成功后用 `checkedBuffer` 核对尺寸和缓冲区，再读像素。临时将 `palette.gif` 换成 `3×1` 的图片时，日志报告 `fixtures/palette.gif palette RGB size expected=3x2 actual=3x1`，并停止读取该样本的像素。保存操作不得覆盖输入样本，也不以压缩文件的字节相等作为通过条件。

MinGW x64 GCC 15.2.0、Release 下，文件名关闭错误回归在修复前报告四处失败：PNG/BMP 的宽窄入口均把空文件报告为保存成功；检查关闭结果后，完整 `api.codec` 通过。正反结果保存在 `build/win/agent-path-1228/mingw/codec-close-{before,after}.xml`。

同一构建目录的非缓冲流回归在增加流错误检查前报告两处失败：有、无 Alpha 的 PNG 均在流已置错误标志时返回 `grOk`；增加检查后，`api.codec` 与 `internal.image_memory` 两项全部通过。内部负例与组合正例分别保存在 `codec-write-before.xml` 和 `codec-write-after.xml`，两份测试及共用辅助头也通过格式检查。本次没有复跑原生后端。

2026-12-26，macOS arm64 下 Core Graphics 和本机 Cairo 离屏探针均通过四种格式及缩放检查。临时将半透明红的期望改为 `0x80810000` 后，测试定位到 `(1,0)` 并返回非零。

2026-12-27，[Windows 原源码和 #403 SDK](../../WINDOWS.md) 均通过 `api.codec`。P0 另核对 BMP 掩码和缩放样本。Debian 结果见[交接记录](../../HANDOFF.md#已知失败)。Windows 像素通过不能排除下文的 UBSan 诊断。

ImageIO 独立解码两个后端保存的文件，PNG 三点和 BMP 六点均符合期望。临时让 PNG 保存只返回成功且不写文件，已有的正确旧图未造成误过。改动一处 BMP 字节期望后，测试定位到对应行和通道字节。

AppleClang 17、C++11、`-DNDEBUG -O2` 下，两个后端均通过五组错误与恢复检查。用临时副本逐次模拟恢复时只返回成功、未写入新图，两后端共十次运行均因尺寸仍为 `3×1` 而失败。另将五次错误调用的返回值都改为 `grOk`，两后端各报告五处断言失败。

### 缩放动态检查

macOS arm64 Debug 下，[指定尺寸加载](../../../src/image_ex.cpp#L142)的普通像素断言通过。以 `-fsanitize=address,undefined -fno-omit-frame-pointer` 编译库和测试后，UBSan 在两个有效样本缩放到 `48×32` 时报告问题。分别调用 `getimage` 加载原始尺寸时未收到这两类诊断。

| 输入 | UBSan 结果 |
| --- | --- |
| `gray.jpg` | [sRGB 查表](../../../src/external/stb_image_resize2.h#L8888)构造了数组范围外的中间指针 |
| `odd.bmp` | [缩放系数打包](../../../src/external/stb_image_resize2.h#L3699)时的 64 位写入未满足 8 字节对齐要求 |

在上述构建目录运行 `ctest -C Debug -R '^api\.codec$' -V` 查看完整诊断。默认可恢复模式下程序仍能返回 0。设置 `UBSAN_OPTIONS=halt_on_error=1` 后会在首个查表诊断处中止。单独运行 ASan 未报告越界读写。
