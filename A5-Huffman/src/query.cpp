#include "query.h"
#include <algorithm>
#include <stdexcept>
#include <limits>

namespace a5 {
using namespace std;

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

// ---- 查询 ----

// 查询某字节的编码；该字符未出现过（无编码）返回 std::nullopt
optional<string> query_code(const CodeTable& codes,Byte ch){
    if(codes[ch].empty()){
        return nullopt;
    }
    return codes[ch];
}

// 查询某字节的频率（未出现返回 0）
uint64_t query_frequency(const FrequencyTable& freq,Byte ch){
    return freq[ch];
}

// 查询某字节的频率+码字+码长（模块7要求查码长，QueryResult 里 code.size() 即码长）
optional<QueryResult> query(const FrequencyTable& freq,const CodeTable& codes,Byte ch){
    if(freq[ch]==0){
        return nullopt;   // 未出现过的字符直接视为查无此字
    }
    QueryResult r;
    r.ch=ch;
    r.frequency=freq[ch];
    r.code=codes[ch];
    return r;
}

vector<QueryResult> query_all(const FrequencyTable& freq,const CodeTable& codes){
    vector<QueryResult> list;
    list.reserve(256);
    for(int b=0;b<256;++b){
        const unsigned char c=static_cast<unsigned char>(b);
        if(freq[c]==0){
            continue;   // 只列出现过的字符
        }
        QueryResult r;
        r.ch=c;
        r.frequency=freq[c];
        r.code=codes[c];
        list.push_back(r);
    }
    sort(list.begin(),list.end(),[](const QueryResult& a,const QueryResult& b){
        if(a.frequency!=b.frequency){
            return a.frequency>b.frequency;   // 频率降序
        }
        return (unsigned char)a.ch<(unsigned char)b.ch;   // 频率相同按字节值升序
    });
    return list;
}

// ---- 更新 ----

// 原来是 DestroyTree + BuildHuffmanT + GenCode 三步，静态链表版原地重建
CodeTable rebuildCodeTable(const FrequencyTable& freq,legacy::HuffmanTree &Tree){
    CodeTable codes;
    Tree=legacy::BuildHuffmanT(freq.data());
    for(int i=0;i<256;i++){
        codes[i]="";
    }
    legacy::GenCode(Tree,Tree.root,"",codes.data());
    return codes;
}

UpdateResult update_frequency(FrequencyTable freq,Byte ch,uint64_t new_value,legacy::HuffmanTree &Tree){
    UpdateResult result;
    bool changed=(freq[ch]!=new_value);
    freq[ch]=new_value;                    // 原来写成 !=，这里改回赋值
    if(changed){
        result.codes=rebuildCodeTable(freq,Tree);              // Tree 是引用，重建后外部指针不会悬垂
    }else{
        // Precondition: tree was built from the supplied freq.
        legacy::GenCode(Tree,Tree.root,"",result.codes.data());
    }
    result.frequencies=freq;
    result.changed=changed;
    return result;
}

UpdateResult increment_frequency(FrequencyTable freq,Byte ch,uint64_t delta,legacy::HuffmanTree &Tree){
    uint64_t sum=freq[ch]+delta;
    if(sum<freq[ch]){
        throw overflow_error("频率加法溢出");   // 原来是未定义的 OVERFLOW
    }
    return update_frequency(freq,ch,sum,Tree);
}

UpdateResult decrement_frequency(FrequencyTable freq,Byte ch,uint64_t delta,legacy::HuffmanTree &Tree){
    if(delta>freq[ch]){
        throw underflow_error("频率减法下溢");   // 原来是未定义的 UNDERFLOW
    }
    uint64_t sum=freq[ch]-delta;
    return update_frequency(freq,ch,sum,Tree);
}
}
