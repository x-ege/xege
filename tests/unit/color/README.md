# 颜色与透明度

[对应任务](../../CHECKLIST.md#颜色与透明度) · [总规划](../../PLAN.md)

## 开发记录

[`unit.color`](color_test.cpp) 使用 `graphics.h` 公开入口和[公共断言](../../common/test_support.h)，不创建图像、窗口或设备，保持 C++11 和 Release 下有效。原有 `0x80643219` 预乘样本与 `0xff80007f` 红色覆盖蓝色样本保留。

第二批补齐通道宏、灰度、HSL/HSV、预乘与反预乘，以及标准颜色插值、快速颜色插值、非预乘和预乘 Alpha 混合。失败日志逐通道给出操作、源色、目标色、因子、期望、实际值和容差。浮点失败包含样本与分量，并拒绝非有限值。

## 实现方案

通过[公开接口](../../../include/ege.zh_CN.h)调用[颜色运算](../../../src/color.cpp)。整数期望使用普通整数乘除和明确的量化步骤，不复用库内按位优化、倒数表或被测函数。灰度与色彩模型使用已知数值。

| 输入和操作 | 预期结果 |
| --- | --- |
| `EGEARGB(128, 17, 34, 51)` 及四个通道提取宏 | `0x80112233`，通道分别为 `128、17、34、51` |
| `EGERGB`、`EGERGBA`、`EGEACOLOR`、`EGECOLORA`、三种灰度组合宏 | 用固定十六进制值核对通道位置、默认 Alpha 和替换 Alpha 后保留的 RGB |
| 纯红、纯绿、纯蓝转灰度 | 分别为 `76、150、29`。黑、白和灰 128 分别为 `0、255、128` |
| 纯红、纯绿、纯蓝转 HSL/HSV 并回转 | 色相分别为 `0°、120°、240°`。饱和度为 `1`，HSL 亮度为 `0.5`，HSV 明度为 `1` |
| 黑、白、灰 64、灰 192 转 HSL/HSV 并回转 | 饱和度为 `0`，亮度与明度为灰阶值除以 `255`。RGB 回转精确相同 |
| 红色色相的两种端点 | `hsl2rgb(360,1,0.5)` 与 `hsv2rgb(360,1,1)` 均为纯红 |
| 预乘 `(128,200,100,50)` | `(128,100,50,25)` |
| 半透明红覆盖不透明蓝 | `alphablend` 为 `(255,128,0,127)` |

预乘与反预乘使用 Alpha `0、1、127、128、254、255`，分别组合 RGB `(200,100,50)`、`(1,127,128)`、`(0,254,255)`。这覆盖透明与不透明端点、低透明度丢失、低通道值和舍入边界。预乘后 RGB 不超过 Alpha。反预乘的输入来自独立计算的量化颜色，不能要求恢复量化前的原始 RGB。

混合使用相同六个源 Alpha 和六个整体因子的笛卡尔积，目标分别是不透明蓝、`(73,19,101,233)` 与透明黑。两种 Alpha 混合都检查带因子和不带因子的重载。预乘输入由独立参考值构造，不调用 `color_premultiply` 生成，以免相关错误相互抵消。

- [`colorblend`](../../../man/api/col/colorblend.htm) 忽略源 Alpha，RGB 按 `round((src × factor + dst × (255-factor))/255)` 量化，目标 Alpha 精确保留。
- [`colorblend_f`](../../../man/api/col/colorblend_f.htm) 使用相同参考值，因子 `0、255` 的所有通道精确相等。指定中间样本仅 RGB 允许相差 `1`，Alpha 仍精确相等。
- [`alphablend`](../../../man/api/col/alphablend.htm) 先将源 Alpha 与整体因子的乘积就近量化，再按该有效 Alpha 混合 RGB。输出 Alpha 为 `round((255 × effectiveAlpha + dstAlpha × (255-effectiveAlpha))/255)`。透明目标用于区分它与颜色插值及预乘混合。
- [`alphablend_premultiplied`](../../../man/api/col/alphablend_premultiplied.htm) 带因子时先将源的四个预乘分量分别就近量化，再计算 `src + dst × (255-srcAlpha)/255`。该接口保留当前整数向下量化，结果按普通整数除法精确比较。这与非预乘混合的就近量化分开验证。

## 验收

- 所有整数通道精确比较，只有上述快速插值的指定中间样本允许 RGB 容差 `1`。
- 预乘参考值为 `round(C × A/255)`。`A>0` 时反预乘为 `round(quantizedC × 255/A)`。透明黑保持零，Alpha 全程不变。
- 有色样本的色相须有限且位于 `[0°,360°]`，按色环最短距离计算误差并要求 `<0.1°`。归一化分量误差 `<0.001`。灰阶色相无定义，仅要求有限，灰阶回转使用色相 `0°`。
- 保留 [`native.ege_text_utility_contract`](../../native/ege_text_utility_contract_test.cpp) 的原有断言。用 `ctest -R '^unit\.color$' --output-on-failure` 单独复测，按 `color` 标签筛选相关原生测试。

### 本地验证和缺陷复现

macOS arm64、AppleClang 17 上，Debug 和 Release 的 `unit.color` 与 `native.ege_text_utility_contract` 均通过。用 C++11 和 `-DNDEBUG` 单独运行也通过。把预乘样本的期望改成 `0x80643218` 后，程序报告实际值不同并返回 1，恢复后通过。

[灰 128 的 HSL 转换](../../../src/color.cpp#L53)把接近 0.5 的亮度归到 0.5，饱和度计算也受影响。Debug 和 Release 实测 `S=0.00392163、L=0.5`，正确值为 `S=0、L=128/255`，均超出 0.001 容差。下列[单独复现](../../README.md#复现已知问题)保留原容差，修复后将该样本并入默认色表。

```sh
cmake -E env EGE_TEST_KNOWN_ISSUES=1 ctest -C Release -R '^unit\.color$' --output-on-failure
```
