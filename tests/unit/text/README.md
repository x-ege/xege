# 文字排版

[对应任务](../../CHECKLIST.md#文字排版) · [总规划](../../PLAN.md)

## 公开用例

[`api.text`](text_test.cpp) 只使用 `graphics.h` 的公开接口，直接创建 `640×320` 离屏图像，不调用 `initgraph`。沿用[公共断言](../../common/test_support.h)，按 C++17 编写，`NDEBUG` 下仍执行检查。原有 `native.ege_text_utility_contract` 保留其后端与工具覆盖。

[共享样本](../../common/text_samples.h)同时供[排版候选图](../../visual/README.md)使用：`EGE 123`、`原生文字`、`EGE 绘图`、空串。中文采用宽字符串的 Unicode 转义，不依赖编译器的源码编码；ASCII 与空串另外核对窄字符串公开重载，编码转换的边界样本仍在[基础工具](../utility/README.md)。

统一调用 `setfont(24, 0, face)`，透明文字背景、白色文字、背景 `RGB(7,11,19)`，`ege_enable_aa(false)`。固定物理锚点 `(320,160)`，位图比例为 1，不涉及窗口缩放。字体按平台选择：

| 平台 | 请求字体 | 验收条件 |
| --- | --- | --- |
| Windows | `Microsoft YaHei` | 运行前记录实际字体与版本，确认四组样本有字形 |
| macOS | `Heiti SC` | 本机解析为 `STHeitiSC-Light`，版本 `17.0d1e2`；CoreText 逐字符检查本批字符均有非零字形 |
| Linux | `Noto Sans CJK SC` | Debian 12 虚拟机中 `fc-match 'Noto Sans CJK SC'` 匹配 `NotoSansCJK-Regular.ttc` 的 SC Regular |

请求名和 `getfont` 的回读不能证明后端实际使用了该字体。非空白像素也无法证明中文正确；候选图仍须按原尺寸检查缺字方框、重叠、基线和截断。字体缺失或回退必须记录为环境差异，不能把方框计作中文字形验收通过。

[Linux CI](../../../.github/workflows/linux-native-cairo-build.yml) 安装 `fontconfig` 和 `fonts-noto-cjk`，用 `fc-match` 核对匹配到的字体族。复核参考图前，另用以下命令检查样本中六个汉字的覆盖。在 Debian 12 上两项均通过。将字体替换为不存在的名称，匹配检查返回 1。以 DejaVu Sans 检查同一组汉字，覆盖检查也返回 1。

```sh
fc-match -f '%{family}\n' 'Noto Sans CJK SC' | grep -Fx 'Noto Sans CJK SC'
fc-list ':charset=539f 751f 6587 5b57 7ed8 56fe' family | grep -Fx 'Noto Sans CJK SC'
```

## 判定规则

1. 每个样本独立记录 `textwidth`、`textheight` 和所有 RGB 非背景像素的数量、包围盒。三个非空样本分别要求宽高为正且有可见像素；每种对齐的正常画面均不得碰到画布边缘。
2. 同一锚点固定顶对齐，依次绘制左、中、右对齐；固定左对齐，依次绘制顶、中、底对齐。包围盒必须按顺序左移或上移，两条对应边的位移分别接近所测宽度或高度的一半、全量，未移动方向的边保持原位。此组样本允许 `2px` 的整数度量与字形边缘舍入误差，不是跨字体像素一致性的承诺。
3. 以未裁剪文字包围盒的水平中点为右边界，在非零原点视口中保留左半幅；将逻辑绘制坐标减去视口原点，使物理锚点保持不变。裁剪后必须仍有可见像素，数量少于完整文字；视口内逐点核对未裁剪参考的 RGB，视口外逐点核对背景全部 ARGB32 位。失败输出样本、真实视口、裁剪开关、物理和逻辑坐标、期望色、实际色及差异数。
4. 空串的宽度必须为零，高度只要求非负，因为后端可能返回零或字体行高。宽串在九种横纵对齐组合下、窄串单独输出后，都逐点确认整个背景的 ARGB32 没有改变。

```sh
ctest --test-dir build/mac-tests -C Release -N -R '^api\.text$'
ctest --test-dir build/mac-tests -C Release -R '^api\.text$' --output-on-failure --no-tests=error
```

## 本机验证记录

macOS 15.7.9 arm64、AppleClang 17.0.0 下，以 `-std=c++17 -O3 -DNDEBUG` 编译本用例，直接链接 `build/phase5-release/libgraphics.a`，返回 0；`-Wall -Wextra -pedantic` 语法检查通过。离屏结果如下，数字只记录此环境：

| 输入 | 度量 | 左顶对齐可见像素 | 半幅裁剪后可见像素 |
| --- | --- | --- | --- |
| `EGE 123` | `93×25` | 435 | 261 |
| `原生文字` | `96×25` | 468 | 275 |
| `EGE 绘图` | `101×25` | 544 | 261 |
| 空串 | `0×0` | 0 | 不裁剪，逐点检查全图 |

Debian 12 x86_64 虚拟机（GCC 12.2、Cairo 1.16）按表中顺序测得 `89×35`、`96×35`、`98×35`、`0×35`。三个非空样本的左顶对齐可见像素数为 629、854、935，裁剪后为 335、462、335。两平台的源码库与 [#403 候选 SDK](../../cmake/README.md#第四批实包记录) 均通过，空串高度不同，均未改写背景。

2026-12-27，[Windows 11 GDI](../../visual/reference/README.md#windows-gdi-复核) 实际字体为微软雅黑，`msyh.ttc` 版本 6.31，字号 24 像素，离屏倍率 1。MSVC v143 x64 Release 按表中顺序测得 `71×24`、`72×24`、`74×24`、`0×0`。非空样本左顶对齐可见像素为 384、494、551，裁剪后为 201、284、201。空串 9 种对齐均未改写背景。原源码和两版 SDK 均通过 `api.text`。

在 `build/phase5-probes/strict17/` 的临时副本分别去掉绘制、强制左对齐、强制顶对齐、关闭裁剪、让空串输出 `X`、只改变视口外一个像素的 Alpha。六种反例均返回 1。最后一例保留 RGB，仍报告 `(0,0)` 的 ARGB32 从 `0xff070b13` 变为 `0xfe070b13`。正例和反例日志分别为该目录的 `text.log` 和对应反例名的 `.log`。

## 实机验收

使用同一输入示例，在默认与高缩放设置下输入“EGE 绘图”，核对上屏字符、顺序和对齐。分别记录系统、后端、实际字体、字号、输入法、缩放和截图。这些结果不计入离屏自动检查；未完成时继续保留对应待办。
