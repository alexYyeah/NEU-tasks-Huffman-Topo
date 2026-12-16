#include<iostream>
#include<string>
#include<queue>
#include<vector>
using namespace std;
struct HuffNode{
    char ch;
    int frequence;
    int lchild,rchild;
    int parent;
};
#define MAX_HUFF_NODE 550
struct HuffmanTree{
    HuffNode nodes[MAX_HUFF_NODE];
    int root;
    int nodecount;
};
struct comparefreq{
    bool operator()(HuffNode* a,HuffNode* b){
        return (a->frequence>b->frequence);
    }
};
//统计频率
void CountFrequence(const string &text,int freq[]);
void InitHuffmanTree(HuffmanTree &T);
HuffmanTree BuildHuffmanT(int freq[]);
//建编码表
void GenCode(HuffmanTree &T,int node,string path,string codes[]);
//编码
string EnCode(const string &text,string codes[]);
//解码
string DeCode(const string &bits,HuffmanTree &T);