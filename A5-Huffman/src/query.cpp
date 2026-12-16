#include "query.h"
#include <algorithm>
#include <stdexcept>
#include <limits>
#include <utility>

namespace a5 {

// ---- 查询 ----

// 查询某字节的编码；该字符未出现过（无编码）返回 std::nullopt
std::optional<std::string> query_code(const CodeTable& codes,Byte ch){
    if(codes[ch].empty()){
        return std::nullopt;
    }
    return codes[ch];
}

// 查询某字节的频率（未出现返回 0）
std::uint64_t query_frequency(const FrequencyTable& freq,Byte ch){
    return freq[ch];
}

// 查询某字节的频率+码字+码长（模块7要求查码长，QueryResult 里 code.size() 即码长）
std::optional<QueryResult> query(const FrequencyTable& freq,const CodeTable& codes,Byte ch){
    if(freq[ch]==0){
        return std::nullopt;   // 未出现过的字符直接视为查无此字
    }
    QueryResult r;
    r.ch=ch;
    r.frequency=freq[ch];
    r.code=codes[ch];
    return r;
}

std::vector<QueryResult> query_all(const FrequencyTable& freq,const CodeTable& codes){
    std::vector<QueryResult> list;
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
        list.push_back(std::move(r));
    }
    std::sort(list.begin(),list.end(),[](const QueryResult& a,const QueryResult& b){
        if(a.frequency!=b.frequency){
            return a.frequency>b.frequency;   // 频率降序
        }
        return (unsigned char)a.ch<(unsigned char)b.ch;   // 频率相同按字节值升序
    });
    return list;
}

// ---- 更新 ----

// 原来是 DestroyTree + BuildHuffmanT + GenCode 三步，静态链表版原地重建
CodeTable rebuildCodeTable(const FrequencyTable& freq,HuffmanTree &Tree){
    CodeTable codes{};
    auto nextTree=BuildHuffmanT(freq);
    GenCode(nextTree,nextTree.root,"",codes);
    Tree=nextTree;
    return codes;
}

UpdateResult update_frequency(FrequencyTable freq,Byte ch,std::uint64_t new_value,HuffmanTree &Tree){
    UpdateResult result;
    bool changed=(freq[ch]!=new_value);
    freq[ch]=new_value;                    // 原来写成 !=，这里改回赋值
    if(changed){
        // 哈夫曼树的结构依赖于所有字符的频率，
        // 任何一个频率变化都必须整棵重建，不能只做局部调整
        result.codes=rebuildCodeTable(freq,Tree);              // Tree 是引用，重建后外部指针不会悬垂
    }else{
        // 前置条件：tree 已经用 freq 构建过。
        GenCode(Tree,Tree.root,"",result.codes);
    }
    result.frequencies=freq;
    result.changed=changed;
    return result;
}

UpdateResult increment_frequency(FrequencyTable freq,Byte ch,std::uint64_t delta,HuffmanTree &Tree){
    if(delta>std::numeric_limits<std::uint64_t>::max()-freq[ch]){
        throw std::overflow_error("频率加法溢出");   // 原来是未定义的 OVERFLOW
    }
    std::uint64_t sum=freq[ch]+delta;
    return update_frequency(freq,ch,sum,Tree);
}

UpdateResult decrement_frequency(FrequencyTable freq,Byte ch,std::uint64_t delta,HuffmanTree &Tree){
    if(delta>freq[ch]){
        throw std::underflow_error("频率减法下溢");   // 原来是未定义的 UNDERFLOW
    }
    std::uint64_t sum=freq[ch]-delta;
    return update_frequency(freq,ch,sum,Tree);
}
}
