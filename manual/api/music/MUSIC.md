# MUSIC

:::{container} illustrated

用 `MUSIC` 对象打开、播放和定位音频文件。每个对象管理一个打开的文件，播放期间请保持对象存活。

![4 秒时间轴上标出播放区间，从第 1000 毫秒到第 3000 毫秒。](play-range.svg)

图中 `Play(1000, 3000)` 从第 1 秒播放到第 3 秒。使用时包含 `<graphics.h>`，或包含 `<ege.h>` 并使用 `ege::MUSIC`。

:::

## 平台支持

| 平台 | 后端与限制 |
| --- | --- |
| Windows | 使用 MCI，格式支持取决于系统设备和解码器。失败时可能返回具体的 MCI 错误码。 |
| macOS | 使用 AVFAudio 和 AudioToolbox。可打开系统支持的音频以及 `.mid`、`.midi`、`.kar` 文件。 |
| Linux | 源码选择 miniaudio，也可在启用 GStreamer 时优先尝试该后端。当前候选 SDK 的独立链接仍待验证，请先检查库和后端依赖。 |

首次验证建议使用本地 PCM WAV 文件。相对路径从程序的工作目录解析。

## 打开与关闭

```cpp
MUSIC();
virtual ~MUSIC();
DWORD OpenFile(const char* filepath);
DWORD OpenFile(const wchar_t* filepath);
int IsOpen();
DWORD Close();
```

`OpenFile` 接收文件路径，打开成功后可开始播放。`IsOpen()` 返回 1 表示已打开，0 表示未打开。使用完毕调用 `Close()` 释放资源，析构时对象也会执行清理。

## 播放与定位

```cpp
DWORD Play(DWORD dwFrom = MUSIC_ERROR, DWORD dwTo = MUSIC_ERROR);
DWORD RepeatPlay(DWORD dwFrom = MUSIC_ERROR, DWORD dwTo = MUSIC_ERROR);
DWORD Pause();
DWORD Stop();
DWORD Seek(DWORD dwTo);
DWORD SetVolume(float value);
```

- `dwFrom`、`dwTo` 是起止位置，单位为毫秒。默认的 `MUSIC_ERROR` 表示不指定该边界。`Play()` 从当前位置播放，`Play(0)` 从头开始。`RepeatPlay` 循环播放。
- `Pause()` 暂停，`Stop()` 停止。需要从头重播时请显式指定起点。
- `Seek(dwTo)` 移动到指定时间。`SetVolume(value)` 的建议范围为 `0.0f` 到 `1.0f`。

## 状态与返回值

`OpenFile`、播放控制、定位、音量设置和 `Close` 成功返回 0，失败返回非零值。应检查是否为零，不能只与 `MUSIC_ERROR` 比较。

```cpp
DWORD GetPosition();
DWORD GetLength();
DWORD GetPlayStatus();
```

`GetPosition()` 和 `GetLength()` 分别返回播放位置和文件时长，单位为毫秒。未打开时返回 `MUSIC_ERROR`。`GetPlayStatus()` 返回状态常量。

| 常量 | 含义 |
| --- | --- |
| `MUSIC_MODE_NOT_OPEN` | 未打开 |
| `MUSIC_MODE_NOT_READY` | 设备未就绪 |
| `MUSIC_MODE_OPEN` | 正在打开 |
| `MUSIC_MODE_PLAY` | 播放中 |
| `MUSIC_MODE_PAUSE` | 已暂停 |
| `MUSIC_MODE_STOP` | 已停止 |
| `MUSIC_MODE_SEEK` | 正在定位 |

## 示例代码

把自己的 `sample.wav` 放在工作目录。程序打开文件并播放，按任意键停止。打开失败返回 1，播放失败返回 2。

```cpp
#include <graphics.h>

int main()
{
    MUSIC audio;
    if (audio.OpenFile("sample.wav") != 0) {
        return 1;
    }
    initgraph(320, 200, INIT_DEFAULT);
    DWORD result = audio.Play(0);
    if (result == 0) {
        getch();
    }
    audio.Close();
    closegraph();
    return result == 0 ? 0 : 2;
}
```
