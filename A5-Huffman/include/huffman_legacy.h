#pragma once
#include<iostream>
#include <cstdint>
#include<string>
#include<queue>
#include<vector>

namespace a5::legacy {
struct HuffNode{
    char ch;
    std::uint64_t frequence;
    int lchild,rchild;
    int parent;
};
inline constexpr int MAX_HUFF_NODE = 550;
struct HuffmanTree{
    HuffNode nodes[MAX_HUFF_NODE];
    int root;
    int nodecount;
};
struct comparefreq{
    bool operator()(const HuffNode* a, const HuffNode* b) const {
        if (a->frequence != b->frequence) {
            return a->frequence > b->frequence;
        }
        return a > b;
    }
};
//统计频率
void CountFrequence(const std::string &text, std::uint64_t freq[]);
// Compatibility with existing A07–A10 callers.
void CountFrequence(const std::string &text,int freq[]);
void InitHuffmanTree(HuffmanTree &T);
HuffmanTree BuildHuffmanT(const std::uint64_t freq[]);
HuffmanTree BuildHuffmanT(int freq[]);
//建编码表
void GenCode(HuffmanTree &T,int node,std::string path,std::string codes[]);
//编码
std::string EnCode(const std::string &text,std::string codes[]);
//解码
std::string DeCode(const std::string &bits,HuffmanTree &T);
}
