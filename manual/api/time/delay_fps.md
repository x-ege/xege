# delay_fps

延迟以 FPS 为准的时间，以实现稳定帧率,具有刷新窗口的功能。

## 函数签名

```cpp
void delay_fps(int fps);
void delay_fps(long fps);
void delay_fps(double fps);
```

## 参数

- `fps` 要得到的帧率，平均延迟 1000/fps 毫秒,并更新 FPS 计数值。这个函数一秒最多能调用 fps 次。

## 返回值

无。
