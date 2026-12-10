#include <iostream>
#include <string>
#include <queue>
#include <cstdlib>
#include<vector>
using namespace std;
//结构体
struct HuffNode{
    char ch;
    int frequence;
    HuffNode* left;
    HuffNode* right;
};
//频率比较器
struct comfrequence{
    bool operator()(HuffNode* a,HuffNode*b){
        return a->frequence>b->frequence;
    }
};
//统计频率
void CountFrequence(const string &text,int freq[]){
    for(int i=0;i<256;i++){
        freq[i]=0;
    }
    for(char c:text){
        freq[(unsigned char)c]++;
    }
}
//哈夫曼树
HuffNode* HuffmanT(int freq[]){
    priority_queue<HuffNode*,vector<HuffNode*>,comfrequence>pq;
    for(int i=0;i<256;i++){
        if(freq[i]>0){
            HuffNode* node=(HuffNode*)malloc(sizeof(HuffNode));
            node->ch=(char)i;
            node->frequence=freq[i];
            node->left=NULL;
            node->right=NULL;
            pq.push(node);
        }
    }
    if(pq.empty()){return NULL;}
    while(pq.size()>1){
        HuffNode* left=pq.top();pq.pop();
        HuffNode* right=pq.top();pq.pop();
        HuffNode* parent=(HuffNode*)malloc(sizeof(HuffNode));
        parent->frequence=left->frequence+right->frequence;
        parent->left=left;
        parent->right=right;
        pq.push(parent);
    }
    return pq.top();
}
//编码表,左0右1
void GenCode(HuffNode* node,string path,string codes[]){
    if(node==NULL){return;}
    if(node->left==NULL&&node->right==NULL){
        codes[(unsigned char)node->ch]=path.empty()?"0":path;
        return;
    }
    GenCode(node->left,path+"0",codes);
    GenCode(node->right,path+"1",codes);
}
//编码
string EnCode(const string &text,string codes[]){
    string bits="";
    for(char c:text){bits+=codes[(unsigned char)c];}
    return bits;
}
//解码
bool isLeaf(HuffNode* node) {
    if (node == NULL) return false;
    return (node->left == NULL && node->right == NULL);
}

string DeCode(const string &bits, HuffNode* root) {
    string results = "";                 
    if (root == NULL) return results;
    if (isLeaf(root)) {
        for (int i = 0; i < (int)bits.size(); i++){ results += root->ch;}
        return results;                    
    }

    HuffNode* now = root;                  
    for (char one : bits) {                 
        if (one == '0') now = now->left;    
        else            now = now->right;   
        if (isLeaf(now)) {
            results += now->ch;            
            now = root;                     
        }
    }
    return results;
}

//释放
void DestroyT(HuffNode* node){
    if(node==NULL){return;}
    DestroyT(node->left);
    DestroyT(node->right);
    free(node);
}