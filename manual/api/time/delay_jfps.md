# delay_jfps

延迟以 FPS 为准的时间，以实现稳定帧率（带跳帧）。

## 函数签名

```cpp
void delay_jfps(int fps);
void delay_jfps(long fps);
void delay_jfps(double fps);
```

## 参数

- `fps` 要得到的帧率，平均延迟 1000/fps 毫秒,并更新 FPS 计数值。这个函数一秒最多能调用 fps 次。注意的是，即使这帧跳过了，仍然会更新FPS计数值。

## 返回值

无。
