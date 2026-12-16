#include "huffman_legacy.h"
#include <limits>
#include <stdexcept>
#include<algorithm>
namespace a5::legacy {
//统计频率
void CountFrequence(const std::string &text, std::uint64_t freq[]) {
    for (int i = 0; i < 256; ++i) freq[i] = 0;
    for (unsigned char c : text) {
        if (freq[c] == std::numeric_limits<std::uint64_t>::max()) {
            throw std::overflow_error("frequency overflow");
        }
        ++freq[c];
    }
}
void CountFrequence(const std::string &text,int freq[]){
    if (text.size() > static_cast<std::size_t>(std::numeric_limits<int>::max())) {
        throw std::length_error("input too large");
    }
    for(int i=0;i<256;i++){
        freq[i]=0;
    }
    for(unsigned char c:text){
        freq[c]++;
    }
}
//初始化静态链表树
void InitHuffmanTree(HuffmanTree &T){
    T.root=-1;
    T.nodecount=0;
    for(int i=0;i<MAX_HUFF_NODE;i++){
        T.nodes[i].ch=0;
        T.nodes[i].frequence=0;
        T.nodes[i].lchild=-1;
        T.nodes[i].rchild=-1;
        T.nodes[i].parent=-1;
    }
}
//建哈夫曼树
HuffmanTree BuildHuffmanT(const std::uint64_t freq[]){
    std::uint64_t total = 0;
    for (int i = 0; i < 256; ++i) {
        if (freq[i] > std::numeric_limits<std::uint64_t>::max() - total) {
            throw std::overflow_error("frequency total overflow");
        }
        total += freq[i];
    }
HuffmanTree T;
InitHuffmanTree(T);
std::priority_queue<HuffNode*,std::vector<HuffNode*>,comparefreq> pq;
for(int i=0;i<256;i++){
    if(freq[i]>0){
        HuffNode* node=&T.nodes[T.nodecount++];
        node->ch=(char)i;
        node->frequence=freq[i];
        node->lchild=-1;
        node->rchild=-1;
        node->parent=-1;
        pq.push(node);
    }
}
if(pq.empty()) {return T;}
if(pq.size()==1){T.root=0;return T;}
while(pq.size()>1){
    HuffNode* a=pq.top();pq.pop();
    HuffNode* b=pq.top();pq.pop();
    HuffNode* parent=&T.nodes[T.nodecount++];
    parent->ch=0;
    parent->frequence=a->frequence+b->frequence;
    parent->lchild=(int)(a-T.nodes);
    parent->rchild=(int)(b-T.nodes);
    parent->parent=-1;
    a->parent=(int)(parent-T.nodes);   // 补：合并后要回指父节点下标
    b->parent=(int)(parent-T.nodes);
    pq.push(parent);
}
T.root=T.nodecount-1;
return T;
}
// 保留 A09/A10 的 int 接口及原有兼容范围。
HuffmanTree BuildHuffmanT(int freq[]) {
    std::uint64_t wide[256]{};
    int total = 0;
    for (int i = 0; i < 256; ++i) {
        if (freq[i] < 0 || freq[i] > std::numeric_limits<int>::max() - total) {
            throw std::invalid_argument("invalid frequency total");
        }
        total += freq[i];
        wide[i] = static_cast<std::uint64_t>(freq[i]);
    }
    return BuildHuffmanT(wide);
}
//生成编码表，左0右1
void GenCode(HuffmanTree &T,int node,std::string path,std::string codes[]){
    if(node==-1){return;}
    if(T.nodes[node].lchild==-1&&T.nodes[node].rchild==-1){
    codes[(unsigned char)T.nodes[node].ch]=path.empty()?"0":path;
    return;
    }
    GenCode(T,T.nodes[node].lchild,path+"0",codes);
    GenCode(T,T.nodes[node].rchild,path+"1",codes);
}
//编码
std::string EnCode(const std::string &text,std::string codes[]){
    std::string bits="";
    for(unsigned char c:text){
        bits+=codes[c];
    }
    return bits;
}
//解码
std::string DeCode(const std::string &bits,HuffmanTree &T){
std::string results="";
int root=T.root;
if(root==-1){return results;}
//
if(T.nodes[root].lchild==-1&&T.nodes[root].rchild==-1){
    results.assign(bits.size(),T.nodes[root].ch);
           
        return results;
}
int cur=root;
for(char bit:bits){
    if(bit=='0'){
        cur=T.nodes[cur].lchild;
    }
    else{
        cur=T.nodes[cur].rchild;
    }
    if(cur==-1){break;}
    if(T.nodes[cur].lchild==-1&&T.nodes[cur].rchild==-1){
        results+=T.nodes[cur].ch;
        cur=root;
    }   
}
  return results;
}
}
