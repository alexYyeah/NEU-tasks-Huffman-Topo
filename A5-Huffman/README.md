# 哈夫曼压缩软件

## 独立构建

在 A5-Huffman 目录运行下列命令。Visual Studio 多配置生成器的程序位于 build/Debug/a5.exe。

~~~sh
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
./build/a5
~~~

## 中文菜单输入说明

启动后先看“当前工作目录”。只输入文件名时，程序会在该目录读写文件。也可以输入完整路径，路径含空格时无需加引号。Windows 建议使用 Windows Terminal，输入和输出采用 UTF-8。

每行输入一项并按回车。例如下面的输入先压缩一行文本，再加载并查询 A 的编码，最后退出。请先确认当前目录没有 sample.huf。

~~~text
1
AAAABBC
sample.huf
5
sample.huf
6
65
0
~~~

## 从样例到查询

1. 选 2，依次输入 samples/basic.txt 和 sample.huf。也可选 1 输入一行文本，或选 3 指定随机长度和非空字节池。
2. 选 5 加载 sample.huf。样例 AAAABBC 的原文长 7 字节，压缩包长 44 字节。短文本的文件头开销可能大于压缩收益。
3. 选 6 输入十进制字节值 65，看到 A 的频率 4、编码 1、长度 1。选 9 按频率降序列出全部已出现符号，同频按字节值升序。选 7 保存制表符分隔的码表。
4. 选 8 指定字节，再选 1 设置、2 增加或 3 减少频率。改动只影响内存中的查询和码表。重新加载可恢复包内模型。要制作新包，请从修改后的原文重新压缩。
5. 选 4 输入 sample.huf 和未占用的还原路径。选 0 或结束输入退出。

所有输出拒绝覆盖。空文件压缩率显示 N/A。程序按字节处理，UTF-8 汉字可能占多个字节。

## 资源和格式

当前应用处理的原文最多为 4 MiB，包含文件、文本、随机数据及读包时声明的原始大小。算法保留了用字符串展开各位的写法，4 MiB 等频输入就需要约 32 MiB 位串空间，校验时还需要临时内存。此限制独立于 HUF1 的 64 位长度字段。

参见 [磁盘格式](../docs/a5_format.md)、[接口](../docs/interfaces.md) 和 [测试方式](../docs/development_guide.md)。
