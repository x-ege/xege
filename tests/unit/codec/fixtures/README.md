# 编解码独立样本

[模块方案与验收](../README.md) · [任务清单](../../../CHECKLIST.md#图像编解码)

四个文件由下列原始字节生成，不经过 XEGE。测试直接读取已提交的文件，编译和运行无需安装生成工具。颜色按从左到右、从上到下排列，纯色分量取 0 或 255。

| 输入 | 尺寸及布局 | 预期 |
| --- | --- | --- |
| [alpha.png](alpha.png) | 3×1，8 位 RGBA，透明黑、Alpha 128 的纯红、不透明蓝 | 原文件的红色分量为 255。解码为预乘 ARGB 后三点为 `00000000`、`80800000`、`ff0000ff` |
| [odd.bmp](odd.bmp) | 3×2，24 位，首行红绿蓝，次行黄品红青 | 文件像素从偏移 54 开始，先存下行。每行 9 字节 BGR 和 3 字节填充 |
| [palette.gif](palette.gif) | 3×2，单帧，不透明 | 首行蓝红绿，次行绿红蓝。逐点比较展开后的 RGB |
| [gray.jpg](gray.jpg) | 8×8，单分量，均匀灰 128 | 中心点 RGB 各分量与 128 相差不超过 1 |

## 生成与复查

可在空目录中用 ImageMagick 7 和 libjpeg-turbo 的 `cjpeg` 重新生成。命令会写入当前目录的四个同名文件。

```sh
printf '\000\000\000\000\377\000\000\200\000\000\377\377' |
  magick -size 3x1 -depth 8 rgba:- -strip -define png:exclude-chunk=all PNG32:alpha.png
printf '\377\000\000\000\377\000\000\000\377\377\377\000\377\000\377\000\377\377' |
  magick -size 3x2 -depth 8 rgb:- -type TrueColor BMP3:odd.bmp
printf '\000\000\377\377\000\000\000\377\000\000\377\000\377\000\000\000\000\377' |
  magick -size 3x2 -depth 8 rgb:- -strip palette.gif
{ printf 'P5\n8 8\n255\n'; printf '\200%.0s' $(seq 1 64); } |
  cjpeg -grayscale -quality 95 >gray.jpg
```

本机使用 ImageMagick 7.1.2-32 和 libjpeg-turbo 3.2.0 生成。用 macOS ImageIO 独立打开四个文件，核对了帧数、尺寸和全部预乘像素。用 `djpeg -grayscale gray.jpg` 确认 64 个灰度值均为 128。不同编码器生成的压缩字节可以不同，验收依据为上表中的解码内容和格式约定。
