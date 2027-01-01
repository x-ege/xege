# setunicodecharmessage

设置字符消息（由 getkey 读取）是否使用 Unicode(UTF-16) 编码。

## 函数签名

```cpp
void setunicodecharmessage(bool enable);
```

## 参数

- `enable` 字符消息是否使用 Unicode(UTF-16) 编码。

| 值 | 描述 |
| --- | --- |
| true | 使用 Unicode(UTF-16) 编码 |
| false | 使用 EGE 代码页所对应的编码 |

## 返回值

无。
