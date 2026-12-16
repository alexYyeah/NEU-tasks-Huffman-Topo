#include "codec.h"
#include "huffman_legacy.h"
#include "input.h"
#include <fstream>
#include <limits>
#include <vector>

namespace a5 {
using namespace std;
using namespace legacy;

// 补位：位串 -> 字节（保留原来的写法，pad 用引用带出）
static vector<uint8_t> BitStringToBytes(const string& bits,int& pad){
    vector<uint8_t> bytes;
    bytes.reserve((bits.size()+7)/8);
    pad=(8-(int)(bits.size()%8))%8;
    uint8_t b=0;
    int cnt=0;
    for(char bit:bits){
        b=static_cast<uint8_t>((b<<1)|(bit-'0'));
        ++cnt;
        if(cnt==8){
            bytes.push_back(b);
            b=0;
            cnt=0;
        }
    }
    if(cnt>0){
        b=static_cast<uint8_t>(b<<(8-cnt));
        bytes.push_back(b);
    }
    return bytes;
}

// 字节 -> 位串（注意 '1' 和 '0' 都是字符）
static string BytesToBitString(const vector<uint8_t>& bytes,int pad){
    string bits;
    bits.reserve(bytes.size()*8);
    for(uint8_t b:bytes){
        for(int i=7;i>=0;--i){
            bits.push_back(((b>>i)&1)?'1':'0');
        }
    }
    if(pad>0 && bits.size()>=static_cast<size_t>(pad)){
        bits.erase(bits.size()-pad);
    }
    return bits;
}

// ===================== 压缩模块（模块4） =====================
bool compress(const string& srcPath, const string& hufPath){
    // 模块1：统一由乙的输入模块读文件
    vector<uint8_t> bytes;
    try{
        bytes=a5::readFile(srcPath);
    }catch(const exception& e){
        cerr<<"源文件打开失败："<<e.what()<<endl;
        return false;
    }
    // A层次不改数据表示：vector<uint8_t> 转 string 交给甲的统计/编码函数
    if(bytes.size()>static_cast<size_t>(numeric_limits<int>::max())){
        cerr<<"源文件大小超出 HufHeader 可表示范围"<<endl;
        return false;
    }
    string raw(bytes.begin(),bytes.end());

    uint64_t freq[256]={0};
    CountFrequence(raw,freq);

    HuffmanTree tree=BuildHuffmanT(freq);          // 静态链表树（值对象，无需 delete）
    string codes[256];
    for(int i=0;i<256;i++){codes[i]="";}
    GenCode(tree,tree.root,"",codes);

    // 编码得到01串
    string bitStr=EnCode(raw,codes);
    int pad=0;
    vector<uint8_t> packData=BitStringToBytes(bitStr,pad);

    // 模块6：改用乙的 HufHeader + writeHufFile（overwrite=true 对接原覆盖语义）
    a5::HufHeader header;
    for(int i=0;i<256;i++){header.freq[i]=static_cast<int>(freq[i]);}
    header.pad=pad;
    header.dataSize=packData.size();
    try{
        a5::writeHufFile(hufPath,header,packData,false);
    }catch(const exception& e){
        cerr<<"压缩输出失败："<<e.what()<<endl;
        return false;
    }

    cout<<"压缩完成，输出："<<hufPath<<endl;
    return true;
}

// ===================== 解压模块（模块5） =====================
bool decompress(const string& hufPath, const string& outPath){
    // 模块6：改用乙的 readHufFile 读头+数据+校验
    a5::HufHeader header;
    vector<uint8_t> packBytes;
    try{
        a5::readHufFile(hufPath,header,packBytes);
    }catch(const exception& e){
        cerr<<"huf 文件读取失败："<<e.what()<<endl;
        return false;
    }

    uint64_t freq[256];
    for(int i=0;i<256;i++){freq[i]=header.freq[i];}
    HuffmanTree tree=BuildHuffmanT(freq);          // 用频率表重建同一棵树
    string text="";
    if(tree.root!=-1){
        string bits=BytesToBitString(packBytes,header.pad);
        text=DeCode(bits,tree);
    }

    // 还原文件是普通文件且需覆盖；模块6的 writeFile 禁止覆盖，故此处保留裸写
    ofstream fout(outPath,ios::binary);
    if(!fout.is_open()){
        cerr<<"解压输出文件打开失败"<<endl;
        return false;
    }
    fout.write(text.data(),text.size());
    fout.close();

    cout<<"解压完成，输出："<<outPath<<endl;
    return true;
}

bool recompress(const string& srcPath,const string& hufPath){
    return compress(srcPath,hufPath);
}
}
