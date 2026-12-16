#pragma once
#include "frequency.h"
#include "huffman_tree.h"
#include "huffman_legacy.h"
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
// Existing public tree interfaces retained; implementation deferred to A13.
UpdateResult update_frequency(FrequencyTable freq, Byte ch, std::uint64_t new_value, HuffmanTree& tree);
UpdateResult increment_frequency(FrequencyTable freq, Byte ch, std::uint64_t delta, HuffmanTree& tree);
UpdateResult decrement_frequency(FrequencyTable freq, Byte ch, std::uint64_t delta, HuffmanTree& tree);
// A11: bridge to the A07 legacy tree, no algorithm rewrite.
FrequencyTable toFrequencyTable(const HufHeader& header);
CodeTable rebuildCodeTable(const FrequencyTable& freq, legacy::HuffmanTree& tree);
UpdateResult update_frequency(FrequencyTable freq, Byte ch, std::uint64_t new_value, legacy::HuffmanTree& tree);
UpdateResult increment_frequency(FrequencyTable freq, Byte ch, std::uint64_t delta, legacy::HuffmanTree& tree);
UpdateResult decrement_frequency(FrequencyTable freq, Byte ch, std::uint64_t delta, legacy::HuffmanTree& tree);
ArchiveInfo query_archive_info(const std::string& hufPath);
bool recompress(const std::string& srcPath,const std::string& hufPath);
}
