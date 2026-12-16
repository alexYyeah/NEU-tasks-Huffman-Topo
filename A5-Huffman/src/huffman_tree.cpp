#include "huffman.h"
#include<algorithm>
//统计频率
void CountFrequence(const string &text,int freq[]){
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
HuffmanTree BuildHuffmanT(int freq[]){
HuffmanTree T;
InitHuffmanTree(T);
priority_queue<HuffNode*,vector<HuffNode*>,comparefreq> pq;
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
//生成编码表，左0右1
void GenCode(HuffmanTree &T,int node,string path,string codes[]){
    if(node==-1){return;}
    if(T.nodes[node].lchild==-1&&T.nodes[node].rchild==-1){
    codes[(unsigned char)T.nodes[node].ch]=path.empty()?"0":path;
    return;
    }
    GenCode(T,T.nodes[node].lchild,path+"0",codes);
    GenCode(T,T.nodes[node].rchild,path+"1",codes);
}
