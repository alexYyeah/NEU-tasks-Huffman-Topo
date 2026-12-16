# 模块接口

## A5

所有接口在 a5 命名空间中。frequency.h 定义 Byte（uint8_t）、Bytes（字节向量）、FrequencyTable（256 项 uint64_t）和 CodeTable（256 项 string）。字符作为下标时先转 unsigned char。

| 入口 | 参数与结果 | 使用约定 |
| --- | --- | --- |
| CountFrequence(text, freq) | string 与频率表引用 | 清零后按字节计数，保留内嵌零 |
| BuildHuffmanT(freq) | 返回 HuffmanTree | 数组下标从 0 起，最多 511 个有效结点，空下标为 -1。父权值相加前检查溢出 |
| GenCode(tree, tree.root, "", codes) | 传入空码表 | 递归左 0 右 1。更新已有模型用 rebuildCodeTable，避免残留旧码 |
| EnCode / DeCode | 原文与位串互转 | 使用同一棵树和码表，非法位及不完整的末尾码字会抛异常 |
| compressBytes(bytes, path) | 原始字节和目标路径 | 失败抛异常。文件入口 compress、recompress 和 decompress 失败返回 false |
| readHufFile(path, header, payload) | 返回已验证的原文 string | 成功后才替换头和载荷。writeHufFile(path, header, payload) 不允许覆盖 |
| query_code / query_frequency / query / query_all | 查询单项或列表 | 未出现时编码与综合查询返回空 optional，频率返回 0 |
| update_frequency / increment_frequency / decrement_frequency | 频率表值副本、字节、数值、树引用 | 传入树须对应传入频率。成功后取 UpdateResult.frequencies、codes 和 changed。数值错误时原模型不变 |
| query_archive_info / inspectArchive | 返回 ArchiveInfo | 读包失败 valid 为 false。ratio 为包长除以原长，原长 0 时界面显示 N/A |
| saveCodeTable | 路径、频率表、码表 | 每行记录十六进制字节、频率、编码和码长，文件已存在时拒绝写入 |

## B11

保留 Edge、CSRGraph 和 topoSort 等后续接口。设计中 h 长度为 n+1，h[n]=m，拓扑排序使用入度副本。当前建图和排序仍会抛出 logic_error。
