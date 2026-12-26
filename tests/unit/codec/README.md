# 图像编解码

[对应任务](../../CHECKLIST.md#图像编解码) · [总规划](../../PLAN.md)

## 开发记录

[`api.codec`](codec_test.cpp) 通过 `graphics.h` 和[公共断言](../../common/test_support.h)在离屏图上运行，不创建窗口。现已用[四个独立样本](fixtures/README.md)核对解码、指定尺寸和缩放后色块方位。保留[绘制后保存回读](../../native/ege_raster_image_contract_test.cpp)作为端到端对照。

CMake 把样本复制到 `<构建目录>/test-artifacts/<配置>/api.codec/fixtures/`。CTest 在该配置的 `api.codec/` 下运行，测试只读样本，运行时不依赖生成工具或网络。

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

## 错误与恢复

同一有效目标依次加载缺失路径、零字节文件、只有 PNG 签名的文件和负宽、负高的有效 PNG。缺失路径应返回 `grFileNotFound`，空文件和损坏文件应返回非 `grOk`，负宽或负高应返回 `grParamError`。每次失败后再加载有效图并核对尺寸和内容。

## 验收

在构建目录运行，按 `codec` 标签可同时检查带有该标签的原生用例。

```sh
ctest -C Release -R '^api\.codec$' --output-on-failure
ctest -C Release -L '^codec$' --output-on-failure
```

每次加载成功后先检查尺寸和缓冲区，再读像素。失败时根据样本名、请求尺寸、坐标、通道及实际值定位。保存操作不得覆盖输入样本，也不以压缩文件的字节相等作为通过条件。

2026-12-26，macOS arm64 下 Core Graphics 和本机 Cairo 离屏探针均通过四种格式及缩放检查。临时将半透明红的期望改为 `0x80810000` 后，测试定位到 `(1,0)` 并返回非零。Windows、Linux 系统实跑待验收。
