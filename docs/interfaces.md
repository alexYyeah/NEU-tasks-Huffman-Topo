# 模块接口（初稿）

头文件中的声明是协作起点，尚未实现的函数会抛出 logic_error。A5 采用 Byte/FrequencyTable/CodeTable；B11 采用 Edge/CSRGraph。接口变更需同步本文档并通知组员。

A5 树结点 0 为空下标，最多 511 个有效结点。B11 的 h 长度为 n+1，h[n]=m；排序使用入度副本。
