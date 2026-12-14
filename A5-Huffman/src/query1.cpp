// ---- 查询 ----

// 查询某字节的编码；该字符未出现过（无编码）返回 std::nullopt
optional<string> query_code(const string codes[], unsigned char ch){
    if(codes[ch].empty()){
        return nullopt;}
    return codes[ch];}

// 查询某字节的频率（未出现返回 0）
uint64_t query_frequency(const int freq[], unsigned char ch){
    return freq[ch];
};

optional<QueryResult> query(const int freq[], unsigned char ch) {
    if (freq[ch] == 0) {
        return nullopt;  // 未出现过的字符直接视为查无此字
    }
    QueryResult r;
    r.ch = ch;
    r.frequency = freq[ch];
    r.code = codes[ch];
    return r;
}
vector<QueryResult> query_all(const int freq[], unsigned char ch) {
    vector<QueryResult> list;
    list.reserve(256);
    for (int b = 0; b < 256; ++b) {
        const unsigned char ch = static_cast<unsigned char>(b);
        if (freq[ch] == 0) {
            continue;  // 只列出现过的字符
        }
        QueryResult r;
        r.ch = ch;
        r.frequency = freq[ch];
        r.code = codes[ch];
        list.push_back(move(r));
    }
    sort(list.begin(), list.end(),[](const QueryResult& a, const QueryResult& b) {
                  if (a.frequency != b.frequency) {
                      return a.frequency > b.frequency;  // 频率降序
                  }
                  return a.ch < b.ch;  // 频率相同按字节值升序
              });
    return list;
}

//更新
static void rebuildT(int freq[],HuffNode* Tree,string codes[]) {
    DestroyTree(Tree);
    Tree=BuildHuffmanT(freq);
    for(int i=0;i<256;i++){
        codes[i]="";
    }
    GenCode(Tree,"",codes);
   
}

UpdateResult update_frequency(int freq[],unsigned char ch,unit64_t new_value,HuffNode* Tree,string codes[]) {
    UpdateResult result;
    bool changed=(freq[ch]!=static_cast<int>(new_value));
    freq[ch]!=static_cast<int>(new_value);
    if(changed){
        rebuildT(freq,Tree,codes);
    }
    for(int i=0;i<256;i++){
        result.frequency[i]=freq[i];
        result.codes[i]=codes[i];
    }
    return result;
}

UpdateResult increment_frequency(int freq[],unsigned char ch,uint64_t delta,HuffNode*Tree,string codes[]){
    uint64_t sum=static_cast<uint64_t>(freq[ch])+delta;
   if(sum<static_cast<uint64_t>(freq[ch])){
    return OVERFLOW;
   }
   return update_frequency(freq,ch,sum,Tree,codes);
}
UpdateResult decrement_frequency(int freq[],unsigned char ch,uint64_t delta,HuffNode*Tree,string codes[]){
    uint64_t sum=static_cast<uint64_t>(freq[ch])-delta;
   if(delta>static_cast<uint64_t>(freq[ch])){
    return UNDERFLOW;
   }
   return update_frequency(freq,ch,sum,Tree,codes);
}
