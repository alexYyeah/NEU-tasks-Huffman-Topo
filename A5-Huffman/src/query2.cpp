#include "query.h"
#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>

namespace a5 {

std::optional<std::string> query_code(const CodeTable& codes, Byte ch) {
    const std::string& code = codes[ch];
    if (code.empty()) {
        return std::nullopt;  // 未出现过的字符没有编码
    }
    return code;
}

std::uint64_t query_frequency(const FrequencyTable& freq, Byte ch) {
    return freq[ch];
}

std::optional<QueryResult> query(const FrequencyTable& freq,
                                 const CodeTable& codes, Byte ch) {
    if (freq[ch] == 0) {
        return std::nullopt;  // 未出现过的字符直接视为查无此字
    }
    QueryResult r;
    r.ch = ch;
    r.frequency = freq[ch];
    r.code = codes[ch];
    return r;
}

std::vector<QueryResult> query_all(const FrequencyTable& freq,
                                   const CodeTable& codes) {
    std::vector<QueryResult> out;
    out.reserve(256);
    for (int b = 0; b < 256; ++b) {
        const Byte ch = static_cast<Byte>(b);
        if (freq[ch] == 0) {
            continue;  // 只列出现过的字符
        }
        QueryResult r;
        r.ch = ch;
        r.frequency = freq[ch];
        r.code = codes[ch];
        out.push_back(std::move(r));
    }
    std::sort(out.begin(), out.end(),
              [](const QueryResult& a, const QueryResult& b) {
                  if (a.frequency != b.frequency) {
                      return a.frequency > b.frequency;  // 频率降序
                  }
                  return a.ch < b.ch;  // 频率相同按字节值升序
              });
    return out;
}

UpdateResult update_frequency(FrequencyTable freq, Byte ch,
                              std::uint64_t new_value, HuffmanTree& tree) {
    UpdateResult res;
    res.changed = (freq[ch] != new_value);
    if (res.changed) {
        // 哈夫曼树的结构依赖于所有字符的频率，
        // 任何一个频率变化都必须整棵重建，不能只做局部调整
        freq[ch] = new_value;
        tree.build(freq);
    }
    res.frequencies = freq;
    res.codes = tree.codes();
    return res;
}

UpdateResult increment_frequency(FrequencyTable freq, Byte ch,
                                 std::uint64_t delta, HuffmanTree& tree) {
    if (delta != 0 && freq[ch] > std::numeric_limits<std::uint64_t>::max() - delta) {
        throw std::overflow_error("increment_frequency: frequency overflow");
    }
    return update_frequency(std::move(freq), ch, freq[ch] + delta, tree);
}

UpdateResult decrement_frequency(FrequencyTable freq, Byte ch,
                                 std::uint64_t delta, HuffmanTree& tree) {
    if (delta > freq[ch]) {
        throw std::underflow_error("decrement_frequency: frequency cannot be negative");
    }
    return update_frequency(std::move(freq), ch, freq[ch] - delta, tree);
}

}  // namespace a5

