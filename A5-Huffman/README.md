# 哈夫曼压缩软件

## 独立构建

在 A5-Huffman 目录运行下列命令。Visual Studio 多配置生成器的程序位于 build/Debug/a5.exe。

~~~sh
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
./build/a5
~~~

## 图形界面与哈夫曼树

图形版与命令行版共用同一套建树、编解码和 HUF1 文件读写代码。默认构建只生成命令行版。图形版需安装 Qt 6 的 Widgets 和 SVG，运行界面测试还需要 Qt Test。在 A5-Huffman 目录中执行以下命令，若 CMake 找不到 Qt，可在第一条命令末尾加上 `-DCMAKE_PREFIX_PATH="Qt 套件目录"`。

~~~sh
cmake -S . -B build-gui -DA5_BUILD_GUI=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build-gui --config Release
ctest --test-dir build-gui -C Release --output-on-failure
~~~

- macOS 使用单配置生成器时，双击 `build-gui/gui/a5_gui.app`。Linux 可运行 `./build-gui/gui/a5_gui`。
- Windows 使用 Visual Studio 生成器时，在对应 Qt 命令行中执行 `windeployqt --release build-gui\gui\Release\a5_gui.exe`，然后双击该程序。分享给组员时请连同生成的 DLL 和插件目录一起打包。

1. 启动时显示 `HUFFMAN`。将输入改为 `AAAABBC`，点击叶子 C 或右侧的 C 行，可看到两条标为 0 的分支高亮，编码为 `00`。滚轮缩放，拖动画布平移，点“适应窗口”查看全树。“导出 SVG”保存完整树图。
2. 可以直接输入文本，也可以点“打开文件”或“随机数据”切换数据来源。点“压缩为 .huf”保存当前原文。中文按 UTF-8 字节统计，树上的 `0xE4` 等标签表示十六进制字节。
3. 点“打开压缩包”加载并校验 .huf，查看码表和压缩率，再点“解压到…”选择新文件名。所有输出均拒绝覆盖已有文件。
4. “查询字节”使用十进制值 0 到 255。“修改频率”可输入新值、`+2` 或 `-1`，只改变树图和码表。再次加载原文或压缩包可恢复。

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
