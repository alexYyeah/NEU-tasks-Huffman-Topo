#pragma once
#include "frequency.h"

namespace a5 {
struct HuffNode{
    char ch;
    std::uint64_t frequence;
    int lchild,rchild;
    int parent;
};
inline constexpr int MAX_HUFF_NODE = 550;
struct HuffmanTree{
    HuffNode nodes[MAX_HUFF_NODE];
    int root=-1;
    int nodecount=0;
};
struct comparefreq{
    bool operator()(const HuffNode* a,const HuffNode* b) const{
        if(a->frequence==b->frequence){return a>b;}
        return (a->frequence>b->frequence);
    }
};
//统计频率
void CountFrequence(const std::string &text,FrequencyTable &freq);
void InitHuffmanTree(HuffmanTree &T);
HuffmanTree BuildHuffmanT(const FrequencyTable &freq);
//建编码表
void GenCode(HuffmanTree &T,int node,std::string path,CodeTable &codes);
//编码
std::string EnCode(const std::string &text,const CodeTable &codes);
//解码
std::string DeCode(const std::string &bits,HuffmanTree &T);
}
