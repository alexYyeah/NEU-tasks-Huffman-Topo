# 三人分工

| 成员 | A5 | B11 |
|---|---|---|
| 甲 | 频率、树、码表、编解码、位流 | 性能对比、查询更新扩展、集成 |
| 乙 | 文件格式、输入、菜单 | 图输入、CSR |
| 丙 | 查询更新、测试及性能 | Kahn 栈排序、环检测、界面与测试 |

第 1 周：冻结接口、核心算法；第 2 周：集成与测试；第 3 周：性能实验、报告和答辩。

A5 维护入口按模块划分。甲维护 huffman、bit_stream、codec，乙维护 input、file_format、aux_output 和 ui_main，丙维护 query、archive_info 和 tests。frequency.h 是公共类型定义，变更前需三方核对。压缩包信息计算沿用了甲的 inspectArchive，丙的 query_archive_info 提供查询入口。
