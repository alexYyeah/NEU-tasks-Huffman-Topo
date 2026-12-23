A5 哈夫曼树可视化  |  Windows x64

启动
请先把整个 ZIP 解压到本地，再双击 a5_gui.exe。
请保留旁边的 DLL、qt.conf 和 platforms 文件夹。无需安装 Qt、CMake 或编译器。
适用于 Windows 10（1809 及以上）和 Windows 11 的 x64 电脑。本程序未做数字签名。

一分钟试用
1. 将输入框内容替换为 AAAABBC，观察三片叶子和根结点的权重 7。
2. 点击 B 或右侧表格中的 B 行，沿着高亮的边从上往下读，编码是 01。
3. 用滚轮缩放、拖动平移。点击“适应窗口”显示整棵树。“导出 SVG”可保存树图。
4. 点击“压缩为 .huf”，保存为新的文件。点击“打开压缩包”，再用“解压到…”保存还原文件。

使用提示
原文最多 4 MiB。中文按 UTF-8 字节统计，树上会出现十六进制标签。
修改频率只影响树和码表。压缩仍使用原始数据。保存时请使用新的文件名。

第三方组件
本程序动态链接 Qt 6.8.3 的 Qt Base 和 Qt SVG，含 Windows 平台插件。
Qt is a trademark of The Qt Company Ltd. Copyright The Qt Company Ltd. and other contributors.
Qt is distributed under the GNU Lesser General Public License version 3.
See licenses/qtbase and licenses/qtsvg for license texts, including the GNU GPL and LGPL.
The matching unmodified Qt Base and Qt SVG source archives, including third-party notices,
are provided alongside this ZIP on the same GitHub release page.
You may replace the Qt libraries with compatible modified builds, and reverse engineer
the application to debug modifications to the LGPL libraries.
Microsoft Visual C++ runtime files are distributed with this application.
Copyright Microsoft Corporation. All rights reserved.

项目与源码
https://github.com/alexYyeah/NEU-tasks-Huffman-Topo/tree/feat/a5-huffman-gui/A5-Huffman
https://github.com/alexYyeah/NEU-tasks-Huffman-Topo/releases
