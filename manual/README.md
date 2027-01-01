# 维护 EGE 开发文档

新版手册目前处于试迁移阶段。源码仓库根目录的 `manual/` 存放内容、模板和构建工具。SDK 中的同名目录只存放静态成品。原有 `man/` 作为旧版保留，不需要同步修改。整体设计和验收范围见[手册设计与迁移](../docs/27.01/手册设计与迁移.md)。

## 构建和预览

从仓库根目录执行以下命令。需要 Python 3.11 或更高版本，CI 使用 3.12。

```sh
python3 -m venv build/manual-env
source build/manual-env/bin/activate
python -m pip install -r manual/requirements.txt
python manual/build.py
```

Windows PowerShell 下可以跳过环境激活，直接调用虚拟环境中的 Python。

```powershell
py -3.12 -m venv build/manual-env
.\build\manual-env\Scripts\python.exe -m pip install -r manual/requirements.txt
.\build\manual-env\Scripts\python.exe manual/build.py
```

打开 `build/manual/index.htm` 即可离线预览。也可以运行 `python -m http.server 8000 --directory build/manual`，访问 [本地首页](http://localhost:8000/index.htm)。每次构建会替换 `build/manual/`，请把修改保存在源码目录。

在 macOS 或 Linux 上可继续执行 `python manual/check.py`。它会检查旧版路径覆盖、API 分类入口、代码组标题和示例附件的一致性，并用 `c++` 对成品中的完整程序做 C++17 语法检查。可通过 `CXX` 指定 GCC 或 Clang 的编译器路径。

## 新增函数或类

1. 在 `api/<分类>/` 新建与接口同名的 Markdown 文件。文件名决定发布路径，请保留原有文件名的大小写。
2. 在该分类的 `index.md` 表格中添加一行，写明相对链接、用途和已知的最低版本。既有函数分类的 `toctree` 会自动收录同级页面。新增分类或独立的类时，将页面加入 `api/index.md` 的正文和 `toctree`。
3. 以 `include/ege.h` 为准核对重载、默认参数和返回类型，再核对 `src/` 中的平台分支、失败路径和资源释放方式。类文档可参考 [MUSIC](api/music/MUSIC.md)，函数页参考 [initgraph](api/env/initgraph.md) 和 [putimage_alphablend](api/img/putimage_alphablend.md)。
4. 运行构建。Sphinx 警告、失效的站内链接、缺失的图片或附件以及从首页不可达的页面都会阻止生成。外部超链接不联网检查。

函数页可以从以下结构开始。标题只有一个一级标题，二级标题自动生成页内目录。示例片段请写明调用前提。

````md
---
api_header: graphics.h
---

# circle

按圆心和半径绘制圆的轮廓。

## 函数签名

```cpp
void circle(int x, int y, int radius, PIMAGE pimg = NULL);
```

## 参数

- `x, y` 圆心坐标。
- `radius` 半径，单位为像素。
- `pimg` 目标图像，默认使用当前绘图目标。

## 返回值

无。

## 示例代码

在已初始化的窗口中绘制一个圆。

```cpp
circle(160, 100, 64);
```
````

可选的 `api_header` 会在面包屑旁显示头文件。参数较多时，参考 [initgraph](api/env/initgraph.md) 的三列表格，按参数、类型、说明排列。手机上最后一列在参数名下方显示。

## 多组重载或示例

在同一个 `code-group` 容器内放两段或更多带 `:caption:` 的 `code-block` 或 `literalinclude`。标题就是切换按钮的文字。每段完整程序的下载链接都放在容器外，指向引用的源文件。直接写一个代码块即可展示单个示例。

````md
:::{container} code-group

```{literalinclude} ../../intro/main.cpp
:language: cpp
:caption: 静态绘图
```

```{literalinclude} animation.cpp
:language: cpp
:caption: 动画循环
```

:::

下载源码　[静态绘图](../../intro/main.cpp) · [动画循环](animation.cpp)
````

上例相对于 `api/env/initgraph.md`。普通二级标题可用 `[初始化模式](#初始化模式)` 跳转，跨页也可以写 `[播放](../music/MUSIC.md#播放与定位)`。

## 示例、插图和链接

短片段用 `cpp` 围栏。完整程序保存为 UTF-8 的 `.cpp` 文件。用 `literalinclude` 展示源码，下载链接指向同一个文件。一节可以放多组示例，浏览器按链接路径保存对应的源文件。快速开始和教程中的完整源码应与下载文件一致。

站内页面链接写相对的 `.md` 路径。插图放在页面附近，写明图片表达的结果。下面的写法以 `intro/index.md` 为例。

````md
[下载 main.cpp](main.cpp)

```{literalinclude} main.cpp
:language: cpp
```

![窗口中央的蓝色实心圆](circle.svg)

相关接口见 [circle](../api/draw/circle.md)。
````

新增教程时把页面放入 `tutorial/`，在 `tutorial/index.md` 所属主题的 `toctree` 中按教学顺序插入 `课号　标题 <文件名>`。同一份目录生成正文和侧栏。保留原课程编号，下载链接单独放在对应的 `literalinclude` 前，浏览器会把它移入源码工具栏。调整快速开始的 `intro/main.cpp` 时，同步核对 `intro/coordinates.svg` 和 `intro/circle.svg` 中的圆心、半径和填充色。

教程和 API 详情页共用 `illustrated` 图文布局。按说明、配图和补充段落排列，桌面右侧显示插图，手机按原文顺序阅读。插图优先使用带 `viewBox` 的 SVG，按 400 × 240 设计。图片的替代文字说明读者应注意的差异。以下路径以 `tutorial/2.md` 为例。

```md
:::{container} illustrated

用 [line](../api/draw/line.md) 指定线段起点和终点。

![线段从 (100, 100) 向右下方延伸到 (500, 200)](line-points.svg)

**试一试**　把终点的纵坐标改成 100，观察线段的方向。

:::
```

视频用原生 `<video controls playsinline preload="none">`，填写本地 `src`、封面 `poster` 和 `aria-label`，正文中写明演示要点。`api/env/initgraph.md` 使用 `_static/circle-motion.mp4` 和同名 SVG 封面。更新 `api/env/animation.cpp` 时核对圆的半径、移动步长和转向位置。

## 示例程序与运行画面

新写的函数示例放在 `manual/demo/`。参考 [环形进度条](api/draw/ege_arc.md)，在 `example-output` 中先放运行画面，再写加粗的标题和一句可以动手验证的说明。容器下方的下载链接与 `literalinclude` 引用同一份源码。SDK 示例直接链接仓库根目录的 `demo/`，教程和社区作品也沿用各自的源文件。

1. 实际编译运行程序，截取绘图区域，避开启动画面。新示例使用 720 × 450 画布。截图保存为 `_static/examples/源文件名.webp`。动画从录屏中选取同名封面，视频保存为无声的 H.264 MP4，使用 `yuv420p` 和 `faststart`。修改配色或参数后重新运行并更新画面。
2. 在 [示例程序](demo/index.md) 或 [社区作品](netfriendsdemo/index.md) 的 `samples` 列表中，每项按四段排列。第一段是链接到截图或视频的缩略图，接着是加粗标题、操作说明、相关页面和源码下载。缩略图用 `loading="lazy"`，替代文字描述运行结果。原程序依赖外部资源时注明运行条件。
3. 运行 `python manual/check.py` 核对画面和源码的对应关系。用浏览器直接打开成品，试一次筛选、放大、播放、Esc 关闭和源码下载。核对手机下的图文顺序，以及深色主题下透明图像的底色。

## 调整界面与排版

首页的「示例程序」和「游戏示例」指向 `demo/index.md` 中的分类标题。标题上方用 MyST 标签固定跳转位置，例如 `(drawing-examples)=`。「示例代码」指向独立页面，分别为[落日与山](demo/sunset.md)、[照片模糊与马赛克](demo/filters.md)、[康奈尔盒的光线追踪](demo/cornell.md)和[正弦曲线与三维波纹](demo/functions.md)。各页通过 `literalinclude` 展示可下载的源码。

首页用 SVG 预览[落日与山](demo/sunset.md)，滑块同步调整太阳和函数调用里的半径。修改 `demo/sunset.cpp` 后，重新运行并更新截图，核对默认半径、山峰坐标和填充色。函数图在浏览器中也用 SVG 绘制，曲线和曲面共用振幅。修改公式时同步核对 `demo/functions.cpp` 的两个视图。

首页的茶壶对照图由同一模型的两张插图叠成。左图 `_static/teapot.webp` 是预先渲染的场景，右图 `_static/teapot-wire.svg` 标出了尺寸和坐标轴。替换时保持两图的视角、投影和画幅一致。拖动滑块到两端和中间，检查壶盖、把手与棋盘格是否对齐。关闭 JavaScript 后仍能看到默认的对照图。

`_static/home/` 存放首页示意图，游戏画面和离线渲染图与 EGE 程序的运行截图分开存放。

- 游戏拼图使用[《超级马里奥兄弟》](https://www.nintendo.com/jp/famicom/software/smb1/index.html)、[Godot Sokoban](https://arikel.itch.io/godot-sokoban) 和《进化之地》的[村庄](https://store.steampowered.com/app/233470/Evoland/)及[最终战](https://www.androidcentral.com/retro-rearview-nostalgic-evoland-hidden-gem-android)截图。首页只用文字注明来源。四张图片直接加载并标注原始宽高，避免绝对定位和裁切导致浏览器无法触发懒加载。发布网站或打包 SDK 前需确认任天堂和 Shiro Games 截图的再分发许可。
- [彩虹吸蜜鹦鹉](https://commons.wikimedia.org/wiki/File:Rainbow_Lorikeet2022.jpg)由 Shea Walsh 拍摄。原图和缩放、裁切、滤镜处理后的图片均采用 [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/)。程序从工作目录读取 720 × 450 的 `demo/lorikeet.jpg`。首页直接使用运行截图 `_static/examples/filters.webp`。
- 康奈尔盒子的 `cornell.webp` 和 `mesh.webp` 由 Blender 离线渲染，共用模型、相机和投影。替换时检查滑块两端及球体轮廓相接处。示例程序用 CPU 光线追踪近似呈现同一场景，对照截图和完整渲染图保存在 `_static/examples/`。

| 修改内容 | 对应文件 |
| --- | --- |
| 主题色、主题选择器 | `_static/themes.css`、`_templates/layout.html` |
| 字体、全站导航、搜索与代码复制 | `_templates/layout.html`、`_static/manual.css`、`_static/manual.js` |
| 首页入口、游戏拼图与绘图示例 | `_templates/home.html`、`_templates/drawing.html`、`_templates/geometry.html`、`_static/home.css`、`_static/home.js`、`_static/home/`、`demo/`、`_static/examples/` |
| API 分类、筛选与图标 | `api/index.md`、`_templates/catalog.html`、`_templates/icons.html`、`_static/catalog.css`、`_static/catalog.js` |
| 阅读页、分类表格、页内目录与代码组 | `_templates/reader.html`、`_static/reader.css`、`_static/reader.js` |
| 示例列表、放大截图与播放录屏 | `demo/index.md`、`netfriendsdemo/index.md`、`_static/gallery.css`、`_static/gallery.js` |

在 `api/index.md` 用二级标题分组。每个模块写成一个列表项，分三段写模块入口、用途和常用接口链接，段落间保留空行。把同一入口加入页末的 `toctree`。新增函数只需维护所属模块的表格和函数页，分类页的筛选会自动使用构建出的页面标题。模块图标按 `cat-目录名` 查找，未指定时使用通用图标。

导航和分类图标取自 [Material Symbols Rounded](https://developers.google.com/fonts/docs/material_symbols)，按需内嵌 SVG。来源、改动和 Apache 2.0 许可见 [material-symbols-LICENSE.txt](_static/material-symbols-LICENSE.txt)。

样式按主题、共用规则和当前页面的顺序加载。API 分类复用阅读页的模板和样式，再加载 `catalog.css`。改配色时在 `themes.css` 调整变量，新增主题时在 `layout.html` 的选项列表中注册，并为主题选择按钮指定明暗图标。检查首页、API 分类、绘图环境与 `initgraph` 在桌面和手机宽度下的显示，尤其是长函数名、参数表和代码复制。

## 构建与发布

- `conf.py` 读取头文件版本、配置 MyST，并在页面中嵌入该页提供下载的 C++ 源码和配套小附件，供断网打开时保存。
- `build.py` 生成静态页面，检查链接并输出本地索引。按 `/`、`Ctrl+K` 或 `⌘K` 搜索，方向键选择，Enter 跳转，Esc 关闭。
- `.github/workflows/manual.yml` 在 PR 中只运行构建和检查，不生成可发布制品；发布工作流调用（传入 `upload_artifact: true`）或手动触发时才打包 `manual-site`。制品的根入口由 `web-index.html` 提供，源码仓库根目录的旧首页保持原样。部署时保留 `_static`、`_images`、`_downloads` 等下划线开头的目录。SDK 工作流从同一制品提取 `manual/` 和 `man/` 两个目录。网站部署脚本也需要先安装本页所列 Python 依赖。
- 发布前断网打开新版入口，搜索 `initgraph` 和“透明混合”，核对标题中的版本、示例复制和下载。确认旧版 `man/index.htm` 仍可单独打开。
