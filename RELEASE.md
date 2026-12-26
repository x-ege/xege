# 版本变更记录

遵循[如何维护更新日志](https://keepachangelog.com/zh-CN/1.0.0/)编写。

## 26.12（发布候选；尚未正式发布）

### 图像读写

- 更新到官方 `stb_image` 2.34，支持 40 字节头的外置 BMP 掩码和 V3 头的内置掩码。新版已移除 Softimage PIC 解码，仍使用该格式的项目请先将图片转换为 PNG。
- 图像缩放改用官方 `stb_image_resize2` 2.52。新版调整了滤波系数计算，部分缩放结果可能与旧版存在像素差异。

### 原生 macOS 支持

- 新增 Core Graphics CPU PixelSurface 绘图后端和 AppKit 窗口/输入后端，
  AppleClang 可直接生成 Mach-O 程序，无需 MinGW/Wine。
- 新增基于 AVFAudio/AudioToolbox 的 macOS `MUSIC` 实现，并覆盖
  无效/损坏文件的错误边界。
- 官方 macOS 预编译库为 `arm64`/`x86_64` universal archive，
  最低部署目标固定为 macOS 11.0；构建使用现代 SDK，不代表在旧版 macOS 11 上全量实测。
- 增加 headless 像素/API 契约、MUSIC 契约、退出码保留、
  AppKit 窗口以及 demo 启动测试。真实窗口测试仍为显式 opt-in，
  摄像头实机/权限测试仍需人工验收。
### 原生 Linux 支持

- 新增 Cairo CPU 绘图与 Xlib 窗口、输入后端；原生 ELF 产物，无需 MinGW/Wine。
- 候选预编译库为 `lib/linux/x86_64/libgraphics.a`，Ubuntu 22.04 x86_64 构建基线；
  其他架构可尝试源码构建。Wayland 需 XWayland，不提供直接 Wayland 后端。
- 增加像素与公共 API 契约检查，以及真实 X11 窗口映射、resize、输入、关闭测试；
  修订窗口测试对真实窗口管理器异步事件与 Xvfb 连接寿命的处理。
- 系统 Cairo/X11/Threads 依赖不嵌入静态库。Cairo toy-font API 不保证复杂文字塑形或
  系统字体 fallback；摄像头实机验收仍待完成。

### 跨平台发布与兼容性

- Windows 保留 GDI/GDI+、MSVC 和 Windows MinGW 支持；非 Windows 平台默认原生。
- 原生后端共享 CPU PixelSurface 和预乘 BGRA 像素语义。Windows 的 `sys_edit`、
  Win32 句柄和资源接口仍为平台特有，macOS/Linux 的兼容签名不代表等价执行；
  Win32 屏保 demo `graph_star` 不在原生平台构建范围；历史 GMP 例程只在 Windows 上
  使用兼容 GMP 工具链并显式启用 `-DEGE_BUILD_LEGACY_GMP_DEMOS=ON` 时构建。
- 修复二次 initgraph 残影、resize 后未绘图时 delay_ms 不刷新、窗口扩大时白边、
  VECTOR3D::GetAngle 钝角、程序自动退出后进程残留以及 Win32 系统键事件异常。
- 原生窗口管理器调整大小时保留原画布重叠区域并刷新，显式 resizewindow 保留原清屏语义。
- 修复原生平台默认 C locale 下宽字符格式化输出失败：宽字符 xyprintf、rectprintf、
  ege_xyprintf 遇到编码错误时仅使用私有 UTF-8 字符类别重试，不修改应用的全局 locale。
- 优化原生 CPU 描边与多边形填充的候选边筛选和行交点复用，保持原有抗锯齿采样、
  混合、虚线、连接与填充规则。大型图形明显加速，但高分辨率复杂场景仍为 CPU 绘图，
  不保证与 Windows GDI+ 相同的帧率。
- 以标准库 MT19937 实现随机数，保持确定性种子并统一跨平台序列，修复 LP64 下 randomf
  接近零、random(n) 几乎恒为零。显式 randomize(seed) 后，旧实现会在第 624 次取值时
  跳过该批次最后一个值；标准 MT19937 不跳过，同种子长序列与旧实现不完全兼容。
  历史第三方许可说明见 THIRD_PARTY_NOTICES.md。
- Windows sys_edit 新增 select/setborder，单行回车不再响铃；新增 Cube Runner 与光污染示例。
- 分离 stb_image、ege_path 等模块，降低未使用相应功能的静态链接负担；统一跨平台线程、
  时间与消息队列，兼容较旧的 mingw-w64 运行时头文件。
- 候选 Windows 库仅提供 v142/v143，预编译最低 linker 14.29.30133；
  不再发布 VS2017 专用 v141 库。MinGW 制品记录实际 GCC/CRT/线程/异常模型，
  Code::Blocks、CLion、RedPanda 分别独立使用匹配工具链，失败不回退其他编译器。
- 修复 closegraph 后再次 initgraph 未应用窗口样式的回归（#306），保留可复用窗口资源语义。
- 增加 native SDK CMake 消费路径、固定源提交与子模块记录、压缩包 SHA-256 校验、
  原始组件许可文本与完整对应源码归档。
  旧插件仍可能只支持 MinGW/Wine，不应视为原生 IDE 集成验收通过。

> 本节是 26.12 候选说明；三平台真实 GUI、SDK 制品独立构建和安装已按候选验收流程验证，
> 正式发布前须核对最终源码与制品的固定版本和验收记录。v25.11 不包含原生 macOS/Linux 后端。

## 25.11

### 新增功能

- 增加相机捕获功能，基于 [ccap](https://github.com/wysaid/CameraCapture) 提供相机驱动，新增 `ege::Camera` 类，支持在 C++17 及以上的编译器中使用。
- 增加鼠标双击检测支持，新增 `mouse_msg::is_doubleclick()` 方法。
- 增加鼠标扩展键的检测（如 XBUTTON1, XBUTTON2）。
- 增加 `ege::measuretext` 函数用于测量 `ege_` 前缀函数绘制的文本宽高。
- 增加 `ege::image_convertcolor` 函数用于转换图像像素的颜色类型。
- 增加快速检测按键动作的函数 `keypress`、`keyrelease`、`keyrepeat`。
- 增加 `ege/types.h` 头文件，提供基础类型定义。
- 增加 `kbhit_console` 函数，与 `getch_console` 配套使用。
- 新增 `ege_compress_bound` 函数用于获取压缩数据的最大长度。
- 新增 `color_type` 枚举，用于指定图像像素的颜色类型（`COLORTYPE_PRGB32`, `COLORTYPE_ARGB32`, `COLORTYPE_RGB32`）。

### 改进

- 使用 `stb_image` 替代 `libpng` 解析图像文件，支持更多图像格式（PNG, JPEG, BMP, GIF, TGA, PSD, HDR, PIC, PNM）。
- 使用轻量的 `sdefl`/`sinfl` 库替代 `zlib` 实现数据压缩/解压，移除 `libpng` 和 `zlib` 依赖。
- 图像像素默认颜色格式由 `ARGB32` 改为 `PRGB32`（预乘Alpha），提升渲染效率。
- `color_t` 类型调整为 `uint32_t`，提高代码一致性。
- C++ 标准不低于 C++11 时，颜色枚举 `COLORS` 底层类型设置为 `uint32_t`，与 `color_t` 一致。
- `ege_` 系列文本输出函数的坐标参数类型由 `int` 改为 `float`，支持更精细的定位。
- 图像读取和保存返回更详细的错误信息，增加 `grInvalidFileFormat` 和 `grUnsupportedFormat` 错误码。
- 增加对 Visual Studio 2026 的支持。
- 优化项目配置，在编译器支持 C++17 时自动开启 C++17，并定义宏 `EGE_ENABLE_CPP17=1`。
- 优化静态库编译参数，同时支持 `/MD` 和 `/MT` 编译。
- MSVC 版本新增 Debug 版本静态库 `graphicsd.lib`，解决 Debug/Release 模式下 STL 不兼容的问题。头文件会根据 `_DEBUG` 宏自动选择正确的库。
- `ege.h` 提供双语版本（英文版为默认版本，中文版 `ege.zh_CN.h` 主要用于生成文档）。
- 示例代码中的 `sprintf` 改为更安全的 `snprintf`。

### 修复

- 修复垂直方向对齐对 `ege_` 文本绘制函数无效的问题。
- 修复调用 `resizewindow` 后图形出现偏移和被裁剪的问题。
- 修复 `resizewindow` 后视口未进行调整的问题。
- 修复 `ege_fillroundrect()` 单圆角半径参数重载无法在指定图像中绘制的问题。
- 修复使用 `lineto` 前未调整当前点的问题。
- 修复 `bar3d` 图形在线条连接点处有突出，以及在图形堆叠时存在重复边的问题。
- 修复自动渲染模式下长时间无绘制操作时不触发刷新的问题。
- 修复 `IMAGE::gentexture` 会引发栈溢出的问题。
- 修复调用 `delay_ms` 时出现帧率误差较大的问题。
- 修复 `getpixel_f` 和 `putpixels_f` 声明和定义不一致的问题。
- 修复 `MUSIC` 需要依赖 `initgraph()` 初始化的问题。
- 修复部分函数使用 `ege_transform_matrix` 参数做变换时崩溃的问题。
- 修复 `ege/button.h` 中调用 `setfillstyle` 时参数位置错误的问题。
- 纠正 `PIMAGE` 和 `PCIMAGE` 的错误混用。

### 调整

- `alpha_type` 枚举值顺序调整：`ALPHATYPE_PREMULTIPLIED` 现为 0，`ALPHATYPE_STRAIGHT` 为 1。
- `putimage_alphablend` 系列函数的参数由 `alpha_type alphaType` 改为 `color_type colorType`，默认值为 `COLORTYPE_PRGB32`。
- 数据压缩相关函数签名调整，参数类型由 `unsigned long` 改为 `uint32_t`。
- `Bound`、`Rect`、`RectF` 类的方法重命名：`isContains` → `contains`，`isOverlaps` → `overlaps`。
- 修正拼写错误：`tranpose` → `transpose`，`flipHorizonal` → `flipHorizontal`。
- `keystate` 返回值改为 `bool` 类型，参数无效时返回 `false`。
- `kbmsg`、`kbhit` 在运行环境退出后的返回值由 `-1` 改为 `0`，防止阻塞。
- 非阻塞或非延时函数不再触发窗口刷新。
- `flushmouse`、`flushkey` 不再触发窗口刷新。
- 调整初始化环境之前所返回的颜色值，允许预先设置窗口背景色。
- `graphics_errors` 数值改为十进制格式，便于调试。

### 新增示例

- 新增五子棋游戏 Demo（支持简单 AI 对战、落棋音效、抗锯齿棋子）。
- 新增排序可视化 Demo。
- 新增蒙特卡洛法绘制二元函数图像 Demo。
- 新增相机波浪效果 Demo。

### 构建与文档

- 移除 `libpng` 和 `zlib` 依赖，简化编译配置。
- 优化 CMake 配置，添加构建选项允许设置不构建示例程序。
- 优化 GitHub Actions 工作流，增加 MinGW Windows 构建。
- 增加编译测试模块，用于发现编译兼容性问题。
- 添加单元测试相关模块和性能测试逻辑。
- 优化发布脚本，支持跨平台（macOS/Linux/Windows）。
- 文档更新：修正多处文档错误，更新示例代码。

## 24.04

### 更新

- 增加 `ege::putimage_rotatetransparent` 方法。
- 增加 `ege::ege_` 系列绘图函数对 `ege::setlinestyle` 的支持。
- 增加 `ege::ege_drawimage` 和 `ege::ege_transform` 系列函数。
- 增加绘制圆角矩形的函数。
- 增加主控台系列函数。
- 现在 `ege::saveimage` 根据后缀名决定将文件保存为 png 还是 bmp 格式。
- 增加 `ege::setcodepage` 控制 EGE 如何解析程序中的 `char*` 字符串。
- 增加 `ege::setunicodecharmessage` 控制字符消息的编码。

### 修复

- 修复 `ege::inputbox_getline` 界面发黑的问题。
- 修正当半径小于等于 20 时，`ege::sector` 函数绘制错误。
- 修正 `ege::setinitmode` 无法改变窗口位置的问题。
- 使 `sys_edit` 的 `isfocus` 方法可用。
- 修复 Windows 10 下创建窗口时白屏的问题。
- 修复在执行 `ege::outputbox_getline` 后 `ege::outtextxy` 有概率无效的问题。

### 变更

- `ege::getimage` 系列函数现在通过返回值表示是否成功。
- 改用支持 GPU 加速的 `AlphaBlend` 函数实现 `ege::putimage_alpha`。
- 将 `ege::resize` 行为改回会填充背景色，并增加不填充背景色的 `ege::resize_f` 函数。
- 按照 CSS 颜色表修改并增加了预定义颜色值定义。
- `INIT_UNICODE` 初始化选项，改为设置 `setunicodecharmessage(true)`，现在 EGE 总是创建 Unicode 窗口。

## [20.08] - 2020-08-31

### 更新

- 库文件名统一为 `graphics[64].lib` 或 `libgraphics[64].a`。
- 初始化图形对象或调用 `resize` 时，支持将图形对象的长或宽设置为 0。
- 增加 `INIT_UNICODE` 初始化选项，此选项会创建 Unicode 窗口。
- 增加 `ege::seticon` 函数，可通过资源 ID 设置窗口图标。
- 增加 `ege::ege_drawtext`，支持绘制文字时使用 Alpha 通道混合，呈现半透明效果。
- 增加 `putpixel_withalpha` 和 `putpixel_withalpha_f` 函数，支持带透明通道绘制像素点。
- 允许在 `initgraph` 前调用 `newimage` 创建图形对象。
- 支持加载资源中 PNG 格式图片。
- 使 `getkey` 可返回 `key_msg_char` 类型的消息，现在 EGE 支持读取输入法输入了。
- 允许在调用 `initgraph` 前设置窗口标题和图标。
- 使用 CMake 作为编译系统。
- 增加之前缺少的键码。
- 使用 `PCIMAGE` 作为 `const IMAGE*` 的别名，并作为某些函数的形参类型。

### 修复

- 修正 `putimage` 系列函数裁剪区计算错误的 BUG。
- 修复了 `initgraph` 的内存泄漏情况。
- 修复了 `setactivepage()` 和 `setvisualpage()` 无法使用的问题。
- 修正 `putpixel` 等函数颜色格式错误。
- 修正关于线型设置的 BUG。
- 修正某些函数传入 `NULL` 时段错误的 BUG。

### 变更

- 从 `ege.h` 中移出 `EgeControlBase` 的定义到 `ege/egecontrolbase.h` 中。
- 默认字体设置为宋体。
- 生成的静态库文件中不再包含 gdiplus 静态库。
- 改用误差更小的 Alpha 通道混合算法。
- `resize` 不再用默认背景色清空图像。（**在 21.09 中重置**）
- 修改了 `initgraph` 的接口定义。
