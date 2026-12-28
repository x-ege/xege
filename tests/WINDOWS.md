# Windows 原生验证记录

## 2026-12-28 本分支验收

在 `test/windows-unittest` 的 `4ea4ae8` 上，MSVC x64 复现了 `unit.color`、`api.pixel`、`api.image`、`api.path`、`visual.clip`、`visual.path` 六项失败。用 `e18a678` 的源码重新构建后，六项均通过。以下证据位于 `build/win/review-1228/`。

| 运行范围 | 结果 | 证据 |
| --- | --- | --- |
| MSVC x64、Win32 与 MinGW x64 GCC 15.2.0 Release，全部非性能用例 | 各配置串行及 `-j 4` 均为 54/54，共 324 次通过 | `{msvc,x86,mingw}/{tests.xml,parallel.xml}` |
| `4cc3cba` 的 Python 自测，`PYTHONUTF8=0` 与 `1` | 各 45/45 | `scripts-final-utf8-{0,1}.log` |
| MSVC x64 ASan，`e18a678` 的无窗口模块与视觉用例 | 33/33 | `asan/tests.xml`、`asan-test.log` |
| LLVM `--units`，模块用例 | 28/28 | `llvm-units/tests.xml`、`llvm-units.log` |
| `4cc3cba` 全新构建的 LLVM `--windows`，含窗口的全部非性能用例 | 54/54，50 份采样 | `llvm-final/tests.xml`、`llvm-final/coverage.json` |
| 独立开启 `EGE_ENABLE_DIAGNOSTIC_TESTS`，周界点序兼容性分歧 | `api.brush` 通过。`api.gradient_square` 缺 576/2,304 点，CTest 返回 8，不计入正常全套 | `steps/gradient.xml`、`steps/gradient.html` |

三个 Release 配置的每轮均校验 54 个不同用例、40 项必测、9 项窗口专用结果及带图 HTML。LLVM 模块运行覆盖 6,658/10,369 行（64.21%）、493/700 个函数（70.43%）与 2,291/4,983 个分支方向（45.98%），原始统计见 `llvm-units/coverage.json`。此覆盖范围不含窗口和视觉用例。

LLVM 全套清点 28 个实现文件，覆盖 8,153/10,369 行（78.63%）、612/700 个函数（87.43%）与 2,852/4,983 个分支方向（57.23%）。首次 `report -dump` 曾停滞，改用单线程输出诊断后，在原有 50 份采样上完成复核，771 条不匹配提示均为零哈希占位，见 `llvm-recheck.log`。在 `4cc3cba` 上全新构建并重新采样后，三项统计与复核结果完全一致，见 `llvm-final.log` 和 `llvm-final/html/index.html`。

- [像素回归](unit/pixel/README.md)增加跨画布四边及完全分离的视口，核对负原点、整数极值、重复点、空批次、非法数量和整批离屏输入，逐张比较完整缓冲。定向证据为 `pixel-outside-ctest.log`。
- [保存失败](unit/codec/README.md#错误与恢复)覆盖 PNG/BMP 宽窄文件名四个入口的关闭失败，以及有、无 Alpha 的 PNG 非缓冲流即时写入失败。核对错误返回、源图保护和恢复。外部流仍由调用方持有，解锁后在同一流重试并回读。前后对照见 `codec-close-before-ctest.log`、`codec-close-ctest.log`、`png-write-before-ctest.log`、`png-stream-ctest.log`。
- 旧 `test_framework` 使用 MSVC 的 PUBLIC `/utf-8` 选项，解决代码页 936 下的 C4819 警告。该选项仅作用于框架自身及链接它的旧测试程序。重建与定向结果见 `framework-utf8.log`、`framework-utf8-ctest.log`。

macOS、Linux 同版、托管 CI 和 ASan 窗口问题仍需分别验收。后文保留原始分支、临时组合及历次覆盖率数字，均对应当时的版本与运行范围。

## 历史轮次

2026-12-27 · [运行说明](README.md) · [任务清单](CHECKLIST.md) · [GDI 参考图](visual/reference/README.md#windows-gdi-复核)

**原始 `chore_unittest` 开启窗口测试后，首轮非性能用例通过 23/30。** 六个用例稳定失败，另一个用例间歇性缺少成功输出。Windows 的 20 项必测中有 14 项通过。原版重复运行仍返回 CTest 退出码 8。只改测试框架后新增一项通过，原有六项失败仍在。

**组合验证有七种配置各通过 33/33，均无跳过。** 在临时源码目录组合各分支的指定文件，保留原有断言和容差。三个本地分支分别提交，未将组合副本作为新的候选版。发布前仍需在实际合并提交上复跑，并单独处理下文的 ASan 和显示环境问题。

## Windows 覆盖率

### 绘图目标与分支复测

从 `19c0eb8` 到 `f39a24b`，Windows 新增 [api.target_state](unit/image/target_state_test.cpp)，另扩展 5 组已有用例。必测清单增至 40 项，窗口清单仍为 9 项。三个配置（MSVC x64、MSVC Win32 和 MinGW x64）分别重复运行 16 组离屏绘图、`api.primitives`、`api.putimage`、`api.codec` 及 2 组窗口测试（输入消息和控制台），各三轮，共 189 次通过。MSVC x64 按工作流验收 9/9 个窗口用例，报告工具通过 34/34。

| Windows x64 LLVM 独立运行范围 | 通过 / 运行 | 行 | 函数 | 分支 |
| --- | ---: | ---: | ---: | ---: |
| `drawing` 离屏绘图 | 16/16 | 56.58% | 60.83% | 39.58% |
| `tests/unit` 目录 | 24/28 | 63.89% | 70.30% | 45.21% |
| 全部非性能用例，含窗口 | 48/54 | 78.35% | 87.37% | 56.55% |
| 排除六项失败后独立重跑，含窗口 | 48/48 | 75.15% | 84.07% | 54.06% |
| [隔离组合](#隔离复测)叠加本轮源码和测试，含窗口 | 56/56 | 78.15% | 87.43% | 56.48% |

MSVC x64 和 clang-cl 都复现了上轮六个失败项，分别为 `unit.color`、`api.pixel`、`api.image`、`api.path`、`visual.clip` 和 `visual.path`。隔离组合通过必测和 GUI 清单，未合入本分支。与[上轮](#合成排版与控件复测)使用同一[统计口径](#复跑覆盖率)，全套计入失败用例经过的代码。复算 28 个实现文件的分母与空配置一致，LLVM 的 790 条哈希提示均为零哈希占位。

| 范围 | 命中行 / 总数 | 命中函数 / 总数 | 命中分支方向 / 总数 | 分支覆盖率变化 |
| --- | ---: | ---: | ---: | ---: |
| `egegapi.cpp` | 2,046/2,469 | 168/179 | 789/1,352 | 49.18% → 58.36% |
| `image.cpp` | 2,331/2,789 | 123/132 | 702/1,232 | 54.05% → 56.98% |
| 上述两项及 `font.cpp`、`ege_path.cpp` | 5,480/6,569 | 399/422 | 1,781/3,154 | 51.40% → 56.47% |
| 整库 | 8,097/10,334 | 609/697 | 2,792/4,937 | 53.27% → 56.55% |

#### 设计复核与复现

- [绘图目标](unit/image/README.md)按图像隔离状态。默认目标与显式图像的测试覆盖了多个接口中重复展开的目标选择宏。LLVM 分支计数会分别计算这些位置。仅供其它后端调用的 CPU 光栅逻辑仍计入分母，未修改分派方式来提高数字。
- [贴图与混合](unit/putimage/README.md)保留视口原点，关闭裁剪后使用物理画布边界。此前 4×3 源图贴到 6×5 画布的视口 (2,2,4,3) 时，逻辑起点 (-1,-1) 在七条未缩放路径上都只写入 2 个像素。缩放时从 (2,1) 取到右下角，本应为 2×2，旧实现用了 4×3。两处修复前、仅修裁剪后、全部修复后，定向用例分别有 41、20、0 处断言失败。共用代码只在 Windows 实测，其它原生后端需单独验证。
- [基础图元](unit/primitives/README.md)按手册区分单一半径与四角优先级。40×40 的圆角矩形使用统一半径 32 与 20，原轮廓有 208 个像素不同，填充有 395 个像素不同。设置空画笔后仍写入 132 个像素。贝塞尔曲线的 4 点样本有 69 个描边像素，追加 1 或 2 个不足一段的点时原实现完全不绘制。修复后保留完整曲线段。
- [图像资源](unit/codec/README.md)和文件复用 GDI+ 缩放逻辑。资源中的 3×1 PNG 请求 (0,4)、(9,0)、(6,3) 时，宽窄接口原来都成功返回 3×1，现分别得到 3×4、9×1、6×3。无缩放时按已知 ARGB 校验，缩放时验证尺寸、通道与文件路径的一致性。两个入口共享的插值算法精度需另行验证。

**仅记录**　[渐变多边形](../man/api/draw/fillpoly_gradient.htm)按周边顺序传入同色的 (8,8)、(56,8)、(56,56)、(8,56)。MSVC 和 MinGW 各三轮均只填充 1,728/2,304 个像素，(16,32) 保持背景。两个实现都按连续三个点组装三角带。改用按边界顺序的多边形剖分可能改变现有调用的颜色插值和覆盖范围，需先确认兼容约定。

### 合成、排版与控件复测

从 `2802e45` 到 `5d2d8fb`，新增 8 项测试，扩展隐藏窗口的输入用例。Windows 必测清单共 39 项，另有 9 项窗口测试。MSVC x64、MSVC Win32 和 MinGW x64 分别将 15 项离屏绘图、5 项输入与原生接口测试、2 项窗口测试各跑三轮，共 198 次通过。MSVC x64 按 GUI 工作流构建并验收 9/9，报告工具通过 34/34。

| Windows x64 LLVM 独立运行范围 | 通过 / 运行 | 行 | 函数 | 分支 |
| --- | ---: | ---: | ---: | ---: |
| `drawing` 离屏绘图 | 15/15 | 55.60% | 60.14% | 35.44% |
| `tests/unit` 目录 | 23/27 | 63.61% | 70.07% | 41.68% |
| 全部非性能用例，含窗口 | 47/53 | 78.10% | 87.19% | 53.27% |
| 排除六项失败后独立重跑，含窗口 | 47/47 | 74.46% | 83.60% | 50.54% |
| [隔离组合](#隔离复测)叠加本轮源码和测试，含窗口 | 55/55 | 77.90% | 87.25% | 53.29% |

全套在 28 个有可执行代码的实现文件中覆盖 8,056/10,315 行、606/695 个函数、2,629/4,935 个分支方向。与[上轮](#绘图边界与窗口复测)使用同一[统计口径](#复跑覆盖率)，计入失败用例实际执行的代码。逐文件核对空配置和实际配置的分母，复算结果一致。LLVM 的 790 条哈希提示均为零哈希占位项。

MSVC x64 和 clang-cl 仍有六项相同的失败，分别为 `unit.color`、`api.pixel`、`api.image`、`api.path`、`visual.clip` 和 `visual.path`。没有放宽断言或更改参考图。隔离副本保留其它分支的修复，单独通过 Windows 必测和 GUI 清单，未合入本分支。

| 实现文件 | 行覆盖率变化 | 命中函数 / 总数 | 分支覆盖率 |
| --- | ---: | ---: | ---: |
| `egegapi.cpp` | 82.60% → 82.60% | 168/179 | 49.18% |
| `ege_path.cpp` | 98.19% → 98.19% | 57/57 | 52.55% |
| `image.cpp` | 80.72% → 82.91% | 120/130 | 54.05% |
| `font.cpp` | 72.85% → 75.55% | 51/54 | 49.32% |
| `image_ex.cpp` | 78.60% → 87.55% | 18/20 | 70.39% |
| `egecontrolbase.cpp` | 63.37% → 88.35% | 19/25 | 82.07% |
| `keyboard.cpp` | 61.95% → 86.73% | 16/17 | 70.83% |
| `mouse.cpp` | 41.89% → 91.89% | 7/7 | 75.00% |
| `camera_capture.cpp` | 0% → 28.71% | 12/32 | 12.90% |
| `music.cpp` | 0% → 73.05% | 14/14 | 61.11% |
| `console.cpp` | 0% → 72.97% | 5/7 | 61.36% |
| `logo.cpp` | 0% → 100% | 2/2 | 无分支 |

前四个绘图文件合计覆盖 5,439/6,550 行（83.04%）、396/420 个函数（94.29%）和 1,620/3,152 个分支方向（51.40%）。剩余 1,532 个未命中分支方向中，`egegapi.cpp` 和 `image.cpp` 合计占 1,252 个。`debug.cpp` 是唯一仍为零覆盖的文件，其 Windows 实现弹出阻塞式错误对话框并结束进程，本轮未触发。

#### 复现与验证范围

- [api.composite_edges](unit/putimage/composite_edges_test.cpp) 比较缩放、透明叠加、裁剪与模糊。原库对 1×1 区域模糊时多写 3 个像素，对 (-2,-3,6,6) 多写 24 个像素。现按交集裁剪，单行或单列只采用有效邻点。将旧行缓冲换成同容量的受检数组后，8194×3 图像的整幅和末两列在两种模糊核中都访问了下标 8192。修复后改用相对下标，超宽区域按需分配一行，并与小图逐项对照。保留原有 `alpha=0` 不更改像素的行为，手册和实现的差异待确认。
- [api.control_drawing](unit/primitives/control_drawing_test.cpp) 同时检查绘图结果与鼠标命中。重挂子控件后旧顺序与层级比较不符。原有捕获在内部重复投递，移到兄弟控件上又会传给兄弟。现只投递一次，并检查预先捕获后点内部仍能获得焦点、遮罩透传及键盘路由。
- [api.text_encoding](unit/text/text_encoding_test.cpp) 对照 UTF-8、GBK 和宽字符排版，覆盖 2,047 至 2,049 个 UTF-16 单元、旋转、矩形对齐与字体回退。[internal.image_memory](unit/codec/image_memory_test.cpp) 用内置 JPEG 比对 GDI+ 与 stb 解码，验证输入缓冲与图像副本相互独立。
- [win32.input_messages](native/win32_input_messages.cpp) 向独立隐藏窗口发送消息。原库将虚拟键 `0xBA` 拆成两个字节，且把高低代理顺序颠倒。现检查虚拟键原值、四字节 UTF-8 和切换编码后清除待配对字符。[internal.input_conversion](unit/utility/input_conversion_test.cpp) 覆盖鼠标各键、双击、滚轮和带符号坐标。跨线程切换编码时的时序以及跨窗口重开的未完成代理对仍待验证。
- [native.ege_music_contract](native/ege_music_contract_test.cpp) 用 100 毫秒静音 WAV 复现定位返回 273 且位置仍为 0。原生 MCI 对照增加 `MCI_TO` 后能定位到 50 毫秒。现验证 25、60、0、50 毫秒及重开，全程不播放。音量命令只在设备关闭时验证错误返回。
- [native.camera_unopened](native/camera_unopened_test.cpp) 在 LLVM 启用摄像头模块、MSVC 和 MinGW 关闭模块时验证未打开状态，不枚举或开启摄像头。[win32.console](native/win32_console.cpp) 在独立进程的私有控制台核对隐藏、显示、清屏、属性和光标位置。

以下命令在开启窗口测试且已构建的目录执行，另见[复跑覆盖率](#复跑覆盖率)。

```powershell
ctest --test-dir $build -C Release -L '^drawing$' --repeat until-fail:3 --no-tests=error --output-on-failure
ctest --test-dir $build -C Release -R '^(internal[.]input_conversion|native[.](camera_unopened|ege_music_contract|ege_control_focus_contract|camera_frame_copy))$' --repeat until-fail:3 --no-tests=error --output-on-failure
ctest --test-dir $build -C Release -R '^win32[.](console|input_messages)$' --repeat until-fail:3 --no-tests=error --output-on-failure
```

### 绘图边界与窗口复测

从 `34652f8` 到 `440bf20`，新增三组离屏测试和两组窗口测试，并扩展已有的路径和像素用例。Windows 必测清单为 32 项，另有 8 项需显式开启窗口测试。MSVC x64、MSVC Win32、MinGW x64 的 11 组离屏绘图和新增 2 组窗口用例各连续通过三轮，共 117 次。MSVC x64 还按 GUI 工作流指定的目标构建并验收了 8/8。以下为与[上一轮](#绘图覆盖率)口径一致的 Windows x64 LLVM 覆盖率。

| 独立运行范围 | 通过 / 运行 | 行 | 函数 | 分支 |
| --- | ---: | ---: | ---: | ---: |
| `drawing` 离屏绘图 | 11/11 | 49.13% | 54.26% | 29.74% |
| `tests/unit` 目录 | 18/22 | 58.51% | 65.80% | 36.43% |
| 全部非性能用例，含窗口 | 39/45 | 71.78% | 79.80% | 47.18% |
| 仅重跑通过的用例，含窗口 | 39/39 | 68.07% | 76.19% | 44.22% |
| [隔离组合](#隔离复测)加本轮改动，含窗口 | 47/47 | 71.59% | 79.89% | 47.19% |

全套覆盖 7,398/10,306 行、553/693 个函数、2,313/4,903 个分支方向。LLVM 报告的 702 条哈希不匹配均为零哈希占位项。全套计入失败用例经过的代码。MSVC x64 与 clang-cl 都复现了 `unit.color`、`api.pixel`、`api.image`、`api.path`、`visual.clip` 和 `visual.path` 六项历史失败。隔离组合在上一轮副本上应用本轮改动，通过 Windows 必测和 GUI 清单，未合入当前分支。

| 全套实现文件 | 行覆盖率变化 | 命中函数 / 总数 | 分支覆盖率 |
| --- | ---: | ---: | ---: |
| `egegapi.cpp` | 80.30% → 82.60% | 168/179 | 49.18% |
| `ege_path.cpp` | 98.19% → 98.19% | 57/57 | 52.55% |
| `image.cpp` | 77.24% → 80.72% | 114/128 | 50.66% |
| `font.cpp` | 72.85% → 72.85% | 51/54 | 41.89% |
| `image_ex.cpp` | 53.22% → 78.60% | 17/20 | 64.47% |
| `graphics.cpp` | 49.54% → 60.84% | 34/46 | 45.49% |
| `keyboard.cpp` | 0% → 61.95% | 12/17 | 41.07% |
| `mouse.cpp` | 0% → 41.89% | 6/7 | 26.25% |

前四个绘图文件合计覆盖 5,340/6,530 行（81.78%）、390/418 个函数（93.30%）及 1,547/3,134 个分支方向（49.36%）。`camera_capture.cpp`、`console.cpp`、`debug.cpp`、`logo.cpp` 和 `music.cpp` 仍未命中。其它后端的专用分支需在对应系统验证。

#### 新增用例及复现方法

- [api.line_edges](unit/primitives/line_edges_test.cpp) 在 64×64 画布用 32×24 视口检查守护区。原库在右边界绘制竖线多写 14 点，在下边界绘制横线多写 25 点。反向线段从视口外进入时会覆盖终点，`NULL_LINE` 也写入像素。按[接口说明](../man/api/draw/line.htm)保留物理坐标，检查取整、零长度、仅接触起点及终点、光标移动和正反向中点。视口关闭裁剪时快速接口仍按视口限制范围，手册未定义其越界行为，本轮保留此行为。
- [api.image_io](unit/codec/image_io_test.cpp) 用带透明度的 2×2 ICO 触发 GDI+ 回退。原库请求 (8,0)、(0,4)、(8,4) 均返回成功但仍为 2×2。现分别得到 8×2、2×4、8×4，与同源 PNG 逐像素比较。还覆盖过大尺寸、缺失资源、宽窄路径和失败恢复。
- [api.target_copy](unit/putimage/target_copy_test.cpp) 检查切换绘图目标、HDC 截图、双视口、重叠自复制和 15 种 ROP。另在 [api.alpha_pixel](unit/pixel/alpha_pixel_test.cpp) 验证极端整数和混合批次，在 [api.path_drawing](unit/path/path_drawing_test.cpp) 验证旋转、非等比缩放、镜像、单列交集及退化路径。
- [win32.page_flip](native/win32_page_flip.cpp) 核对四个绘图页和客户区采样。原库在 `window_setviewport(8,6,88,56)` 后仍从 (0,0) 显示，交换宽高时不调整窗口，刷新还会恢复画布尺寸。现独立检查手动刷新、自动重绘、尺寸交换和 `resizewindow` 后的原点。
- [win32.input_messages](native/win32_input_messages.cpp) 只向本进程创建的隐藏窗口发送消息，检查修饰键、字符编码、滚轮坐标和队列清空。原库累加 65,531 和 5、6 两种重复批次时分别回绕至 0、1。现饱和到 65,535，读取后清零。

在已构建且开启 `EGE_ENABLE_WINDOW_TESTS` 的 Windows 测试目录中，可以分别复测以下两组。完整覆盖率另见[复跑覆盖率](#复跑覆盖率)。

```powershell
ctest --test-dir build/cov-all -C Release -L '^drawing$' --repeat until-fail:3 --no-tests=error --output-on-failure
ctest --test-dir build/cov-all -C Release -L '^window$' -LE '^performance$' --no-tests=error --output-on-failure --output-junit gui.xml
python -B tests/common/check_ctest.py --windows-gui build/cov-all/gui.xml
```

### 绘图覆盖率

在 `test/windows-unittest` 的 `c153f2f6` 上增加八组 Windows 离屏测试，沿用[首轮基线](#首轮基线)的构建和计数方式。可在已构建的 Windows 测试目录按 `drawing` 标签单独运行，也可按[复跑覆盖率](#复跑覆盖率)生成完整报告。

```powershell
ctest --test-dir build/cov-all -C Release -L '^drawing$' --no-tests=error --output-on-failure
```

| 测试 | 验证内容 |
| --- | --- |
| [api.classic](unit/primitives/classic_test.cpp) | 线段裁剪、相对移动、曲线、圆弧、扇形、圆角、填充边界 |
| [api.enhanced](unit/primitives/enhanced_test.cpp) | GDI+ 线帽、连接、虚线、贝塞尔曲线、圆角与扫角方向 |
| [api.brush](unit/primitives/brush_test.cpp) | 渐变颜色、纹理采样和缩放、清除及视口范围 |
| [api.alpha_pixel](unit/pixel/alpha_pixel_test.cpp) | Alpha 边界值、裁剪开关、未写入的像素及通道 |
| [api.blit](unit/putimage/blit_test.cpp) | 色键、掩码、预乘 Alpha、缩放、旋转、模糊 |
| [api.path_drawing](unit/path/path_drawing_test.cpp) | 填充规则、闭合、克隆、加宽、变形、展平及文字路径 |
| [api.rotate_blend](unit/putimage/rotate_blend_test.cpp) | 旋转、缩放、透明色、插值与整体透明度组合，检查源图和目标图 |
| [api.text_drawing](unit/text/text_drawing_test.cpp) | 字体、测量、光标、窄宽字符、背景、旋转、格式化与裁剪恢复 |

MSVC x64、MSVC Win32 和 MinGW x64 各连续运行三次，八组均通过。下表为 Windows x64 的 LLVM 插桩结果。完整运行包含失败用例中实际执行的代码。单测目录含 `unit.*`、`api.*` 和 `internal.*`。

| 运行范围 | 通过 / 运行 | 行 | 函数 | 分支 |
| --- | ---: | ---: | ---: | ---: |
| 仅新增绘图 | 8/8 | 43.68% | 47.03% | 25.31% |
| `tests/unit` 目录 | 15/19 | 56.83% | 62.66% | 34.66% |
| 全部非性能用例，含窗口 | 34/40 | 66.61% | 72.79% | 42.28% |
| 仅重跑通过的 34 项，含窗口 | 34/34 | 62.32% | 68.16% | 39.12% |
| [隔离组合](#隔离复测)加本轮改动，含窗口 | 42/42 | 66.42% | 72.91% | 42.26% |

全套覆盖 6,855/10,292 行、503/691 个函数、2,066/4,887 个分支方向。LLVM 的 555 条哈希不匹配明细均为零哈希占位项。未插桩的 MSVC x64 也通过 34/40。六项原有失败仍是 `unit.color`、`api.pixel`、`api.image`、`api.path`、`visual.clip`、`visual.path`。隔离组合仅用于验证，未合并到当前分支。

| 全套运行，按实现文件 | 行覆盖率变化 | 函数覆盖率变化 | 分支覆盖率变化 |
| --- | ---: | ---: | ---: |
| `egegapi.cpp` | 28.96% → 80.30% | 33.52% → 91.62% | 17.41% → 46.65% |
| `ege_path.cpp` | 29.98% → 98.19% | 35.09% → 100% | 14.60% → 52.19% |
| `image.cpp` | 39.70% → 77.24% | 54.69% → 77.34% | 26.36% → 47.86% |
| `font.cpp` | 37.47% → 72.85% | 44.44% → 94.44% | 22.30% → 41.89% |

**旋转贴图回归。** 将 16×16 纹理旋转 45°，目标为填充 `0x5D0000FF` 的 48×48 图像。[旋转](../man/api/img/putimage_rotate.htm)和[旋转缩放](../man/api/img/putimage_rotatezoom.htm)在整体透明度为 0 时应保留全部目标像素。修复前，MSVC 和 MinGW 各三轮均复现八种组合失败，其中一次首个差异为 `(23,14)` 变为 `0x000000FE`。在共用的软件绘制路径跳过零透明度写入，保留公开入口对空纹理的检查。

**当时的缺口。** `image.cpp` 仍有 628 行未执行，可优先补默认绘图目标的 `getimage`、`putimage` 重载和资源加载失败恢复。`egegapi.cpp` 仍有 487 行未执行，包含窗口视口和翻页，适合纳入窗口用例。`ege_path.cpp` 已命中全部 57 个函数，仍有 131 个分支方向未执行。对平台专用实现应在相应后端复测。

### 首轮基线

2026-12-27，Windows 11 x64，GDI/GDI+，VS 2022 的 Windows SDK 与运行库，LLVM 22.1.6，Ninja，C++17。保留 Release 的 `NDEBUG`，用 `/Od` 关闭优化。启用摄像头编译，不打开任何设备。剔除性能程序。每行都是独立运行，包含断言失败前后实际执行的路径。窗口消息、焦点和鼠标位置会影响少量计数。

| 版本及范围 | 通过 / 运行 | 行 | 函数 | 分支 |
| --- | ---: | ---: | ---: | ---: |
| `origin/master` · `a6531501`，含窗口 | 8/8 | 20.07% | 24.71% | 11.98% |
| `chore_unittest` · `e0673600`，含窗口 | 24/30 | 38.29% | 44.28% | 25.53% |
| `test/windows-unittest` · `40a2139a`，含窗口 | 25/31 | 37.58% | 43.85% | 25.08% |
| 本轮优化后，`tests/unit` 目录 | 7/11 | 26.79% | 31.98% | 17.01% |
| 本轮优化后，关闭窗口用例 | 20/26 | 31.35% | 36.47% | 20.47% |
| 本轮优化后，含窗口 | 26/32 | 38.07% | 44.14% | 25.57% |
| 本轮优化后，仅重跑通过的 26 项，含窗口 | 26/26 | 32.36% | 36.76% | 21.45% |
| [临时组合](#隔离复测)加本轮测试，含窗口 | 34/34 | 38.08% | 44.52% | 25.59% |

本轮以 `40a2139a` 为起点，仅改动测试和 CI。完整运行覆盖 3,917/10,289 行、305/691 个函数、1,249/4,885 个分支方向。主线和临时组合使用各自的库源码，分母不同。目录统计含两个 `unit.*`、八个 `api.*` 和一个 `internal.*`。仅匹配 `^unit\.` 会漏掉九项。单测目录的四项失败为 `unit.color`、`api.pixel`、`api.image`、`api.path`，完整运行另有 `visual.clip` 和 `visual.path`。VS 2022 v143 Release 复现相同六项，差异见[原分支结果](#原分支结果)。

- `native.camera_frame_copy` 在 Windows 使用合成 BGRA 数据，增加末行无填充、空目标、失败输出清零及超长跨度检查。帧复制实现从 0/65 行变为 58/65 行，分支覆盖 35/38。采集设备实现仍为 0/310 行。
- `visual.alpha` 从 20 个中心点扩大到 30,720 个色带像素。临时副本只翻转首个像素的蓝通道，旧版通过，新版返回 1 并报出 `(24,24)` 和 1 个差异点。
- GUI 作业按 `window` 标签运行六项并检查 JUnit。v143 本地两次复现重开成功行缺失，沿用 `077662ac` 的输出刷新后单项连续 10 次通过，整组 6/6。尚未在托管运行器验收。
- 首轮建议优先补 `egegapi.cpp` 的视口、Alpha 写入与变换，以及 `image.cpp` 的缩放、裁剪及解码失败恢复。两文件合计 3,418 行未执行，占全部 6,372 行未执行代码的 53.6%。本轮 `keyboard.cpp`、`mouse.cpp` 及 `music.cpp` 均未命中，建议用定向窗口消息和独立的音频后端测试补齐。

### 复跑覆盖率

在 VS x64 开发者命令环境中准备 CMake 3.21+、Ninja、Python 3.8+、同一套 LLVM 的 `clang`、`clang-cl`、`llvm-profdata`、`llvm-cov` 和 x64 profile 运行库。初始化 ccap 子模块。以下三条命令任选，每次给一个尚不存在的目录，避免旧对象或计数混入。

```powershell
python -B tests/common/windows_coverage.py build/cov-units --units
python -B tests/common/windows_coverage.py build/cov-headless
python -B tests/common/windows_coverage.py build/cov-all --windows
```

[脚本](common/windows_coverage.py)默认关闭窗口，`--windows` 要求交互桌面。输出 `html/index.html`、`coverage.json`、`tests.xml` 和 `llvm-report.txt`。断言失败时仍生成覆盖率，返回 CTest 的退出码。缺少必测项、跳过用例或计数数量异常时终止统计。

按 XEGE 静态库的全部 `src/**/*.cpp` 目标文件统计，包括从未链接进测试程序的模块。排除头文件、第三方源码、示例和测试自身。31 个目标中 28 个有可统计实现，另外三个为当前配置下的空兼容单元和两个外部压缩头的包装单元。CMake 构建检查计入通过数。每个非 CMake 用例应产生一份独立计数。LLVM 在多个目标上报告重复的零哈希占位项，首轮 540 条明细全部为零哈希。脚本校对警告数量，拒绝非零哈希不匹配，并逐文件核对空计数下的行、函数和分支分母。

## 环境和范围

- Windows 11 Pro x64，内部版本 26100，Intel Core Ultra 7 265。GDI/GDI+，有交互式桌面。GameViewer 虚拟显示器报告 3840×2160、144 Hz，可用逻辑工作区 2560×1392。
- C++17。MSVC v142、v143、v145 分别为 19.29、19.44、19.51。MinGW-w64 x64 分别为 GCC 15.2 / 运行库 13 和 GCC 11.2 / 运行库 9.0.0。CMake 3.31.9，VS 2026 用随附的 4.3.1。Python 3.14、PowerShell 7 和 Git Bash。
- 功能统计使用 `-LE '^performance$'`。窗口开关控制需桌面的用例，摄像头编译开关和设备测试开关分开。未采集相机图像，未测试真实输入法交互、扬声器输出和旧版 Windows。
- 按 2026-12-26 至 27 日可见的远端分支及作者检查。下列六个分支的末次提交均为 `yixy-only`。本地分支起点为当时的 `master`（`bed15189`），测试分支再快进到对应远端版本。

## 原分支结果

| `chore_unittest` · `e0673600` | 通过 / 执行 | 备注 |
| --- | --- | --- |
| VS 2022 x64 Release 并行及串行、Debug | 各 23/30 | 窗口开，摄像头编译关 |
| MinGW-w64 13 x64 Release | 23/30 | 显式设置 CC 和 CXX。初次为 22/30，子工程误选 MSVC，找不到 `kernel32.lib` |
| VS 2019、VS 2026 x64 和 VS 2022 Win32 Release | 各 19/25 | 窗口关，摄像头编译开，六项失败相同 |
| VS 2022 x64 Release 独立目录重放 | 24/30 | 这次捕获到窗口成功标志，六项稳定失败仍在 |

| 失败用例 | 最小可观察差异 | 复测 |
| --- | --- | --- |
| `unit.color` | 灰 128 的 HSL 饱和度为 0.00392163，期望 0。亮度为 0.5，期望 0.501961。容差均为 0.001 | P0 通过 |
| `api.pixel` | 视口 `(2,2,6,6)` 开裁剪时单点多写 2 点，关裁剪时单点少写 2 点、批量少写 4 点 | P0 通过 |
| `api.image` | `resize`、`resize_f` 到 8×7 后都保留旧视口 `(1,1,5,4)` 和裁剪开关，期望完整视口且关闭裁剪 | P0 通过 |
| `visual.clip` | 保护点 `(80,39)`、`(47,72)` 从背景色变成红色 | P0 通过 |
| `api.path` | 路径已正确绘制，但带图像的 `inpath(40,30)`、`instroke(30,30)` 均返回假 | Windows 修复通过 |
| `visual.path` | 视口原点 `(32,24)`，旋转再平移后，`(25,27)` 得到 `(225,129)`，期望视口内的 `(193,105)`。画面相同 | Windows 修复通过 |
| `win32.public_reinitialize_window` | 进程可返回 0，但 CTest 管道未收到完整成功行。带阶段标记的副本到达末尾，原程序也有正常轮次 | 在退出前刷新标准输出，保留成功正则和所有窗口检查 |

`api.primitives`、`api.putimage`、`api.codec`、`api.text`、`unit.utility`、`internal.utility` 和两个头文件用例均通过。覆盖代码页 936 和 UTF-8。控件焦点及普通窗口重开通过，直接返回和先调用 `closegraph` 两条退出路径均保留 42。窗口重建的输出问题与下文旧 SDK 中的实际超时分开统计。

## 分支对照

| 分支和原始提交 | 本机验证 |
| --- | --- |
| `chore_unittest` · `e0673600` | 见上表。修正 Git Bash 调用、嵌套 CMake 的 Ninja 路径和测量窗口位置。核对五幅 GDI 图，补测基准输入。两种 Python UTF-8 模式各运行 45 项脚本测试，均通过 |
| `work/26.12-p0` · `dc189a21` | 原有非性能用例在 MSVC、MinGW 各 7/8，缺窗口成功标志。另跑 256 个灰阶、视口读写、8 种 BMP 掩码样本、双通道 sRGB 的 4 种布局 × 3 个宽度、3×2 到 48×32 缩放、无效尺寸后恢复和控件焦点。临时移植的原生样本将局部名 `small` 改名以避开 Windows SDK 宏 |
| `fix/26.12-verified-defects` · `fdfd78df` | 原有非性能用例在 MSVC、MinGW 各 6/7，缺窗口成功标志。独立包含 `ege_math.h`、音乐文件缺失状态通过。同一对象循环 5 次打开中文名静音 WAV、查询 100 ms 时长并重复关闭，两套工具链均通过。Linux 链接修复仍需在 Linux 验收 |
| `submodule/ccap_update` · `5824fb52` | 子模块 `355fe3dd`。MSVC、两种 MinGW 各 3/3，摄像头示例可链接。在缺少相关声明的 MinGW-w64 9 头文件环境检查 Media Foundation 导入，验证移除旧兼容头后的构建 |
| `docs/new_docs` · `d22f36e3` | Windows 构建并检查 327 页，核对 322 个旧页面路径，51 个完整示例通过 C++17 语法检查 |
| `2612_verson_plan` · `ad58fee` | 仅规划文档，未发现新增的 Windows 可执行路径 |

### 隔离复测

在独立目录从 Git 导出源码。每行沿用同一套公共测试，新增的原生或 CMake 用例会增加分母。以下行均开启窗口测试。

| 组合 | 通过 / 执行 | 仍失败 |
| --- | --- | --- |
| 测试改动 `1fc19450`，库保持原样，MSVC 和 MinGW x64 | 各 24/31 | 上表七项。另按本文示例重跑 MSVC 得 25/31，捕获到窗口成功行 |
| 测试改动加 P0 `30e5150e`，MinGW x64 | 29/32 | 两项路径测试及窗口成功标志 |
| 测试改动加 Windows 修复 `dae36547`，MinGW x64 | 28/32 | `unit.color`、`api.pixel`、`api.image`、`visual.clip` |
| 上述改动加已验证缺陷分支相关文件和 ccap 更新 | 各 33/33 | 七组均无失败，20 项必测各执行一次并通过 |

组合时将 P0 的 `src/`、`tests/cmake/source_standard/` 与顶层 CMake 配置应用到测试副本。再合入 Windows 路径、变换、公开头、重开测试、CMake 配置和新增的路径契约。采用 `fdfd78df` 的 `src/ege_math.h`、`src/music.cpp`、`src/music_backend/music_backend.h`。应用 ccap 的 CMake 差异，移除旧 MF 兼容头，启用摄像头编译。没有改变设备测试开关。

七组为 VS 2019 x64 Release、VS 2022 x64 Release 和 Debug、VS 2022 Win32 Release、VS 2026 x64 Release、MinGW-w64 13 和 9 x64 Release。七份窗口 BMP 的 SHA-256 均为 `fb488f0cd8aa7036ca633767b27fe34225cf5916d545068439c7e09a11768bbe`。

### 已确认并提交

- `fix/windows-gdi-contracts`（`dae36547`）。带图像的命中检测将设备坐标转换到 GDI+ 路径坐标，三参数重载保持原有行为。公开矩阵与计算结果相对于视口，重置时保留视口。分别在 MSVC x64、Win32 和 MinGW x64 运行前后对照，命中与变换两组各从 6 处失败降为 0。视口原点设为 `(20,15)` 后重置，20×20 的矩形从绘制 0 点恢复到 400 点。另修复成功行刷新、子工程生成器和编译器传递、旧测试库 UTF-8 编译。独立分支各 8/8，与更新后的 `origin/master`（`a6531501`）临时合并验证各 9/9。
- `test/windows-p0`（`30e5150e`）。原 `cmake.source_standard` 在外层 Win32 时可以误用 x64 并报告通过。只在外层指定 Ninja 路径时也可能无法配置子工程。现传递平台、工具集、编译器和构建程序，检查指针宽度。两种复现配置的子工程和库均构建成功，故意将 64 位目标与 4 字节指针预期配对能正确报错。
- `test/windows-unittest`（代码至 `1fc19450`）。用 Git Bash 运行入口测试并为子构建传递 Ninja 路径。基准窗口按工作区定位，消除默认层叠位置变化对比较的干扰。测试框架通过 HWND 查询显隐状态，修复六种非纯色图案未写回及临时图像泄漏。小图保留亚微秒耗时，吞吐量按一次采样实际调用次数计算，部分失败时汇总按实际通过数输出。细节见下文。

## 独立 SDK

使用 [SDK 独立工程](cmake/README.md#独立-sdk-消费)显式选择头文件和静态库。25.11、#403（26.12.0，`3a03bff9`）在 VS 2022 x64 和 MinGW x64 的 `sdk.consumer` 均通过。它只检查基础像素读写。

另将 10 个公开用例和 5 个渲染场景分别链接两版 SDK。VS 2022 x64、Win32 和 MinGW-w64 13 x64 的结果一致。独立的裁剪对照不计入 15 项。

| SDK | 通过 / 执行 | 观察 |
| --- | --- | --- |
| 25.11 | 4/15 | 仅工具、图元、文字、SDK 调用通过。`api.putimage` 重复异常退出，MinGW 调试栈为 `testRotation` → `putimage_rotate` |
| #403 | 9/15 | 稳定失败名单与原源码相同。相对 25.11，贴图、编解码、透明混合图、旋转图和文字图通过 |

另跑生命周期和音乐程序，三种配置结果一致。

- 两版直接退出和主动关闭后退出均返回 42。25.11 重开时未去掉标题栏，缺失文件打开失败后 `Play()` 返回 0，期望 `MUSIC_ERROR`。#403 通过这两组检查。
- #403 自带的重开用例和仅增加输出刷新的对照各重复三次均完成。使用后续版本增加的回调重建用例时，#403 在 30 秒超时。带步骤日志的临时副本已看到自动呈现像素，在首次 `onUpdate` 的 `closegraph()` 后进入 `initgraph(..., target=24)`，10 秒内未返回。相同副本链接 `e0673600` 的源码库能完成两种模式切换。仅记录历史包差异。

## 性能测量

**历史程序。** MSVC、MinGW x64 Release 最终分别串行通过全部 7 个 `putimage_*` 程序，含 8K 透明贴图。早期多进程同时运行曾超时。历史程序按退出状态和内部日志检查，不用于建立跨版本性能基线。

- 新增 `win32.benchmark_inputs`，原框架在图案生成、原地填充和窗口显隐上共失败 16 处。两个工具链下，单独做 31 批图案生成与释放时，第 0 至 30 批 GDI 对象由 105 增至 2055，修复后维持 42。带非零 RGB 且 Alpha 为 128 的复杂图从 0/31 恢复到 31/31。
- MSVC 连续两次在小图上得到 0 毫秒。移除整微秒截断后，保留原预热次数、迭代次数和正耗时断言。每种工具链运行三轮，基础贴图的 396 组均值均为正。单次调用的 `平均毫秒 × 每秒操作数 / 1000` 从 100 回到 1。故意安排一项成功、一项失败时，汇总由 0/2 回到 1/2。

**双版本基准。** 统一使用 `c680efbb` 的测量程序。两种工具链各做六轮，交替安排两版 SDK 的先后顺序。共 144 次，120 份有效 CSV，24 次 `performance.window.4k` 因客户区与画布不匹配返回 77。1080p 客户区映射为 2880×1620 物理像素。未测独立呈现帧率，保留 `INCOMPLETE` 和 `RECHECK`。

下表为每轮 7 批单次耗时中位数相对 25.11 的变化，再取六轮变化率的中位数。正值表示耗时增加。窗口列只计 `flushwindow()`，不能由此推导屏幕帧率。

| 工具链 | 1080p 复制 | 4K 复制 | 1080p Alpha | 4K Alpha | 1080p 窗口 |
| --- | ---: | ---: | ---: | ---: | ---: |
| MSVC v143 | −1.46% | +3.86% | 0.00% | −0.55% | −5.93% |
| MinGW-w64 13 | +0.12% | +0.84% | −0.05% | −0.23% | +1.55% |

MSVC 4K 复制的六轮变化为 +3.02%、+3.10%、+7.11%、−11.35%、+4.61%、+4.91%。波动较大，继续保留复测项。

## 仅记录的问题

1. **ASan 窗口异常。** 组合源码关闭相机编译，以 MSVC x64 Release 加 `/O1 /fsanitize=address /Zi`，31/33。`win32.window_evidence` 和 `native.ege_window_reopen_contract` 报告 `heap-use-after-free`，栈中有 `SogouPY.ime`。前一轮相同两项在默认环境三轮共 0/6，仅在对照进程调用 `ImmDisableIME(-1)` 后 6/6。同一窗口图像哈希一致。归因尚不充分，未改系统设置、未关闭正式测试的输入法、未添加抑制规则。
2. **视口外读取。** 在 `(2,2,6,6)` 视口下，`getpixel(-1,0)` 在两种裁剪设置下都能读到物理点 `(1,2)`。读操作应否跟随写入裁剪尚需明确，保留现状。
3. **资源观察范围。** 控件和路径分别循环 1,000 次，另将路径延长到 20,000 次。两套工具链末尾均为 12 个 GDI 和 4 个 USER 对象，后段进程句柄与专用字节稳定。该结果只覆盖执行过的负载。

## 从仓库根目录复测

在带桌面的 PowerShell 7 中按实际检出的分支操作，使用新的构建目录。以下命令用于包含 `chore_unittest` 的版本。原版和仅改测试的分支预期仍会返回失败。报告生成与必测名单检查分别执行，保留 CTest 原始退出码。

```powershell
$dir = "build/win-check-$(Get-Date -Format yyyyMMdd-HHmmss)"
$opts = @(
  '-DEGE_BUILD_TEST=ON', '-DEGE_BUILD_DEMO=OFF', '-DEGE_BUILD_TEMP=OFF',
  '-DEGE_ENABLE_CPP17=ON', '-DCMAKE_CXX_STANDARD=17',
  '-DCMAKE_CXX_STANDARD_REQUIRED=ON', '-DCMAKE_CXX_EXTENSIONS=OFF',
  '-DEGE_ENABLE_CAMERA_CAPTURE=OFF', '-DEGE_ENABLE_CAMERA_TESTS=OFF',
  '-DEGE_ENABLE_WINDOW_TESTS=ON', '-DEGE_ENABLE_PERFORMANCE_TESTS=OFF'
)
cmake -S . -B $dir -G "Visual Studio 17 2022" -A x64 -T v143 @opts
if ($LASTEXITCODE) { throw "CMake configure failed" }
cmake --build $dir --config Release --parallel 4
if ($LASTEXITCODE) { throw "Build failed" }
ctest --test-dir $dir -C Release -j 4 -LE '^performance$' --no-tests=error --output-on-failure --output-junit tests.xml
$rc = $LASTEXITCODE
python -B tests/common/check_ctest.py "$dir/tests.xml"
$required = $LASTEXITCODE
python -B tests/common/ctest_report.py "$dir/tests.xml" --config Release --ctest-exit-code $rc --read-labels
if ($LASTEXITCODE) { throw "HTML report failed" }
if ($rc -or $required) { throw "CTest $rc, required $required. See $dir/tests.html" }
```

MinGW 用新目录，将配置行的生成器参数换为 `-G Ninja -DCMAKE_BUILD_TYPE=Release`，在当前进程设置 `$env:CC=(Get-Command gcc.exe).Source`、`$env:CXX=(Get-Command g++.exe).Source` 并把 Ninja 所在目录加入 PATH。用 Git for Windows 的 Bash 运行 `tasks.sh`，避免误入 WSL。本机指定上述 MSVC 构建目录实测，`--list-tests --test-module visual` 列出 5 项，`--test-case api.codec` 返回 0，`--test-case unit.color` 返回 8，两次运行均生成 XML 和 HTML。

单独运行历史程序用 `ctest --test-dir $dir -C Release -j 1 -R '^putimage_' --output-on-failure`。双版本测量按[独立 SDK 工程](cmake/README.md#第六批双版本性能链接)和[性能说明](tests/README.md)执行。归档每轮 XML、HTML、`Testing/Temporary/LastTest.log` 与 `test-artifacts/`，后续运行会更新同名文件。
