#include "huffman_tree.h"   
#include <queue>
#include <vector>
#include <functional>
using namespace std;
namespace a5 {
void HuffmanTree::build(const FrequencyTable& frequencies){
    for(int i=0;i<512;i++){
        nodes_[i].weight=0;
        nodes_[i].ch=0;
        nodes_[i].parent=-1;
        nodes_[i].lchild=-1;
        nodes_[i].rchild=-1;
    }
    root_=-1;
    int nodecount=0;  
    struct compareweight{
        bool operator()(HTNode* a,HTNode* b){
            return (a->weight>b->weight);
        }
    };
    priority_queue<HTNode*,vector<HTNode*>,compareweight> pq;

    for(int i=0;i<256;i++){
        if(frequencies[i]>0){
            HTNode* node=&nodes_[nodecount++];
            node->weight=frequencies[i];
            node->ch=(Byte)i;
            node->lchild=-1;
            node->rchild=-1;
            node->parent=-1;
            pq.push(node);
        }
    }
    if(pq.empty()) {root_=-1;return;}         
    if(pq.size()==1){root_=0;return;}          
    while(pq.size()>1){
        HTNode* a=pq.top();pq.pop();
        HTNode* b=pq.top();pq.pop();
        HTNode* parent=&nodes_[nodecount++];
        parent->weight=a->weight+b->weight;
        parent->ch=0;
        parent->lchild=(int)(a-nodes_.data());
        parent->rchild=(int)(b-nodes_.data());
        parent->parent=-1;
        a->parent=(int)(parent-nodes_.data());   
        b->parent=(int)(parent-nodes_.data());
        pq.push(parent);
    }
    root_=(int)(pq.top()-nodes_.data());        }
CodeTable HuffmanTree::codes() const{
    CodeTable table{};                         
    if(root_==-1){return table;}                

    function<void(int,string)> genCode=[&](int node,string path){
        if(node==-1){return;}
        if(nodes_[node].lchild==-1&&nodes_[node].rchild==-1){
            table[(unsigned char)nodes_[node].ch]=path.empty()?"0":path; 
            return;
        }
        genCode(nodes_[node].lchild,path+"0");
        genCode(nodes_[node].rchild,path+"1");
    };
    genCode(root_,"");
    return table;
}

} // namespace a5

