#pragma once
#include "huffman.h"
#include "codec.h"
#include <optional>
#include <string>
#include <vector>
namespace a5 {
struct QueryResult {
    Byte ch{};
    std::uint64_t frequency{};
    std::string code{};
};
struct UpdateResult {
    FrequencyTable frequencies{};
    CodeTable codes{};
    bool changed{};
};
std::optional<std::string> query_code(const CodeTable& codes, Byte ch);
std::uint64_t query_frequency(const FrequencyTable& freq, Byte ch);
std::optional<QueryResult> query(const FrequencyTable& freq, const CodeTable& codes, Byte ch);
std::vector<QueryResult> query_all(const FrequencyTable& freq, const CodeTable& codes);
CodeTable rebuildCodeTable(const FrequencyTable& freq, HuffmanTree& tree);
UpdateResult update_frequency(FrequencyTable freq, Byte ch, std::uint64_t new_value, HuffmanTree& tree);
UpdateResult increment_frequency(FrequencyTable freq, Byte ch, std::uint64_t delta, HuffmanTree& tree);
UpdateResult decrement_frequency(FrequencyTable freq, Byte ch, std::uint64_t delta, HuffmanTree& tree);
ArchiveInfo query_archive_info(const std::string& hufPath);
}
