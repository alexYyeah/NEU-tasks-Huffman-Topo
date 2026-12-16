#include "query.h"
#include <algorithm>
#include <limits>
#include <stdexcept>
namespace a5 {
FrequencyTable toFrequencyTable(const HufHeader& header) {
    FrequencyTable freq{};
    const auto limit = static_cast<std::uint64_t>(std::numeric_limits<int>::max());
    std::uint64_t total = 0;
    for (std::size_t i = 0; i < freq.size(); ++i) {
        if (header.freq[i] < 0) throw std::invalid_argument("negative frequency");
        freq[i] = static_cast<std::uint64_t>(header.freq[i]);
        if (freq[i] > limit - total) throw std::overflow_error("HufHeader exceeds existing int range");
        total += freq[i];
    }
    return freq;
}
CodeTable rebuildCodeTable(const FrequencyTable& freq, legacy::HuffmanTree& tree) {
    auto nextTree = legacy::BuildHuffmanT(freq.data());
    CodeTable codes{};
    legacy::GenCode(nextTree, nextTree.root, "", codes.data());
    tree = nextTree;
    return codes;
}
std::optional<std::string> query_code(const CodeTable& codes, Byte ch) {
    if (codes[ch].empty()) return std::nullopt;
    return codes[ch];
}
std::uint64_t query_frequency(const FrequencyTable& freq, Byte ch) {
    return freq[ch];
}
std::optional<QueryResult> query(const FrequencyTable& freq, const CodeTable& codes, Byte ch) {
    if (freq[ch] == 0) return std::nullopt;
    return QueryResult{ch, freq[ch], codes[ch]};
}
std::vector<QueryResult> query_all(const FrequencyTable& freq, const CodeTable& codes) {
    std::vector<QueryResult> list;
    list.reserve(256);
    for (std::size_t b = 0; b < freq.size(); ++b) {
        const auto ch = static_cast<Byte>(b);
        if (freq[ch] == 0) continue;
        list.push_back({ch, freq[ch], codes[ch]});
    }
    std::sort(list.begin(), list.end(), [](const QueryResult& a, const QueryResult& b) {
        if (a.frequency != b.frequency) return a.frequency > b.frequency;
        return a.ch < b.ch;
    });
    return list;
}
UpdateResult update_frequency(FrequencyTable freq, Byte ch, std::uint64_t new_value, legacy::HuffmanTree& tree) {
    UpdateResult result{};
    result.changed = freq[ch] != new_value;
    freq[ch] = new_value;
    result.frequencies = freq;
    if (result.changed) {
        result.codes = rebuildCodeTable(freq, tree);
    } else {
        // Precondition: tree was built from the supplied freq.
        legacy::GenCode(tree, tree.root, "", result.codes.data());
    }
    return result;
}
UpdateResult increment_frequency(FrequencyTable freq, Byte ch, std::uint64_t delta, legacy::HuffmanTree& tree) {
    if (delta > std::numeric_limits<std::uint64_t>::max() - freq[ch]) {
        throw std::overflow_error("frequency addition overflow");
    }
    return update_frequency(freq, ch, freq[ch] + delta, tree);
}
UpdateResult decrement_frequency(FrequencyTable freq, Byte ch, std::uint64_t delta, legacy::HuffmanTree& tree) {
    if (delta > freq[ch]) throw std::underflow_error("frequency subtraction underflow");
    return update_frequency(freq, ch, freq[ch] - delta, tree);
}
ArchiveInfo query_archive_info(const std::string& hufPath) {
    return inspectArchive(hufPath);
}
}
