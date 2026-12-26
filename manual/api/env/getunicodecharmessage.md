# getunicodecharmessage

获取字符消息(由 getkey 读取)是否使用 Unicode(UTF-16) 编码的设置。

## 函数签名

```cpp
bool getunicodecharmessage();
```

## 参数

无。

## 返回值

字符消息是否使用 Unicode(UTF-16) 编码。

| 值 | 描述 |
| --- | --- |
| true | 使用 Unicode(UTF-16) 编码 |
| false | 使用 EGE 代码页所对应的编码 |
