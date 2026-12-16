#include "codec.h"
#include "huffman.h"
#include "bit_stream.h"
#include "input.h"
#include <iostream>

namespace a5 {

// ===================== 压缩模块（模块4） =====================
void compressBytes(const Bytes& bytes,const std::string& hufPath){
    checkFileSize(bytes.size());
    // A层次不改数据表示：vector<uint8_t> 转 string 交给甲的统计/编码函数
    std::string raw(bytes.begin(),bytes.end());

    HufHeader header;
    auto& freq=header.freq;
    CountFrequence(raw,freq);

    HuffmanTree tree=BuildHuffmanT(freq);          // 静态链表树（值对象，无需 delete）
    CodeTable codes;
    GenCode(tree,tree.root,"",codes);

    // 编码得到01串
    std::string bitStr=EnCode(raw,codes);
    int pad=0;
    Bytes packData=BitStringToBytes(bitStr,pad);

    // 模块6：改用乙的 HufHeader + writeHufFile
    header.pad=pad;
    header.dataSize=packData.size();
    a5::writeHufFile(hufPath,header,packData);
}

bool compress(const std::string& srcPath, const std::string& hufPath){
    // 模块1：统一由乙的输入模块读文件
    try{
        compressBytes(a5::readFile(srcPath,maxRawBytes),hufPath);
    }catch(const std::exception& e){
        std::cerr<<"压缩失败："<<e.what()<<std::endl;
        return false;
    }
    return true;
}

// ===================== 解压模块（模块5） =====================
bool decompress(const std::string& hufPath, const std::string& outPath){
    // 模块6：改用乙的 readHufFile 读头+数据+校验
    a5::HufHeader header;
    Bytes packBytes;
    try{
        auto text=a5::readHufFile(hufPath,header,packBytes);
        a5::writeFile(outPath,Bytes(text.begin(),text.end()));
    }catch(const std::exception& e){
        std::cerr<<"解压失败："<<e.what()<<std::endl;
        return false;
    }
    return true;
}

bool recompress(const std::string& srcPath,const std::string& hufPath){
    return compress(srcPath,hufPath);
}
}
