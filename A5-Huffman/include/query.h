#pragma once
// 查询与更新 — 依赖 frequency.h 与 huffman_tree.h
#include "frequency.h"
#include "huffman_tree.h"
#include <optional>
#include <string>
#include <vector>

namespace a5 {

// 一次查询的结果：字符、频率、对应的哈夫曼编码
struct QueryResult {
    Byte ch{};
    std::uint64_t frequency{};
    std::string code{};  // 空串表示该字符无编码（未出现过）
};

// 更新的结果：更新后的频率表 + 重建后的码表
struct UpdateResult {
    FrequencyTable frequencies{};  // 更新后的频率表
    CodeTable codes{};             // 重建后的新码表
    bool changed{};                // 频率是否真的发生了变化
};

// ---- 查询 ----

// 查询某字节的编码；该字符未出现过（无编码）返回 std::nullopt
std::optional<std::string> query_code(const CodeTable& codes, Byte ch);

// 查询某字节的频率（未出现返回 0）
std::uint64_t query_frequency(const FrequencyTable& freq, Byte ch);

// 综合查询：同时返回频率与编码；字符未出现时返回 std::nullopt
std::optional<QueryResult> query(const FrequencyTable& freq,
                                 const CodeTable& codes, Byte ch);

// 列出所有已出现字符的查询结果，
// 排序规则：频率降序，频率相同按字节值升序
std::vector<QueryResult> query_all(const FrequencyTable& freq,
                                   const CodeTable& codes);

// ---- 更新 ----

// 前置条件：tree 已经用 freq 构建过（否则 codes() 无意义）。
// 将 ch 的频率改为 new_value；若频率发生变化则重建哈夫曼树。
UpdateResult update_frequency(FrequencyTable freq, Byte ch,
                              std::uint64_t new_value, HuffmanTree& tree);

// 将 ch 的频率增加 delta（delta 为 0 时不重建），等价于 update_frequency(freq, ch, freq[ch] + delta, tree)
// 若发生溢出（freq[ch] + delta 超过 uint64 上限）抛出 std::overflow_error
UpdateResult increment_frequency(FrequencyTable freq, Byte ch,
                                 std::uint64_t delta, HuffmanTree& tree);

// 将 ch 的频率减少 delta；若 delta 大于当前频率，抛出 std::underflow_error（频率不允许为负）
UpdateResult decrement_frequency(FrequencyTable freq, Byte ch,
                                 std::uint64_t delta, HuffmanTree& tree);

}  // namespace a5
