# keystate

:::{container} illustrated

判断键盘或鼠标上的某个键当前是否按下。查询状态不会从消息队列中取走按键消息。

![左、上、右、下方向键的虚拟键码依次为 0x25、0x26、0x27、0x28，右方向键已按下](input-arrows.svg)

按住图中蓝色的右方向键时，`keystate(key_right)` 返回 `true`。松开后再查询，返回 `false`。

:::

## 函数签名

```cpp
bool keystate(int key);
```

## 参数

- `key` 是 [key_code_e](key_code_e.md) 中定义的虚拟键码。字母键和主键盘数字键的键码分别对应大写字母和数字字符的 ASCII 值。例如，查询 A 键时可传入 `key_A`、`65` 或 `'A'`。

## 返回值

返回非 0 值表示这个按键处于按下状态，返回 0 则按键没有处于按下状态。
EGE 根据窗口收到的按下和松开消息更新状态。窗口失去焦点后，记录的状态可能与实际按键状态不同。

## 补充说明

用 [mousepos()](mousepos.md) 获取当前指针位置。要获取点击时的位置，请读取 [mouse_msg](mouse_msg.md) 中的坐标。

## 示例代码1

```cpp
if (keystate(key_esc))
{
    // ESC键按下了
}
```

## 示例代码2

```cpp
if (keystate(key_A))
{
    // A键按下了
}
```

## 示例代码3

```cpp
if (keystate(key_mouse_l))
{
    // 鼠标左键按下了
}
```
