# is_run

检查绘图环境的退出标志。需要在用户关闭窗口后自行清理资源时，创建窗口时请指定 `INIT_NOFORCEEXIT` 或 `INIT_ANIMATION`。

## 函数签名

```cpp
bool is_run();
```

## 参数

无。

## 返回值

已收到退出请求或窗口退出标志已设置时返回 `false`，否则返回 `true`。不能用它判断窗口是否可见。[closegraph](closegraph.md) 仅隐藏窗口。

## 示例代码

见 [initgraph](initgraph.md) 的事件循环和[基础动画示例](../../tutorial/21.md)。
