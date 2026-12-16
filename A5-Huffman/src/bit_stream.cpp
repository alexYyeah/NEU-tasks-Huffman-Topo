#include "bit_stream.h"
#include <stdexcept>

namespace a5 {
// 补位：位串 -> 字节（保留原来的写法，pad 用引用带出）
Bytes BitStringToBytes(const std::string& bits,int& pad){
    Bytes bytes;
    bytes.reserve(bits.size()/8+(bits.size()%8!=0));
    pad=(8-(int)(bits.size()%8))%8;
    Byte b=0;
    int cnt=0;
    for(char bit:bits){
        if(bit!='0'&&bit!='1'){throw std::invalid_argument("非法编码位");}
        b=static_cast<Byte>((b<<1)|(bit-'0'));
        ++cnt;
        if(cnt==8){
            bytes.push_back(b);
            b=0;
            cnt=0;
        }
    }
    if(cnt>0){
        b=static_cast<Byte>(b<<(8-cnt));
        bytes.push_back(b);
    }
    return bytes;
}

// 字节 -> 位串（注意 '1' 和 '0' 都是字符）
std::string BytesToBitString(const Bytes& bytes,int pad){
    std::string bits;
    if(pad<0||pad>7||(bytes.empty()&&pad!=0)){
        throw std::invalid_argument("非法 pad");
    }
    if(bytes.size()>bits.max_size()/8){
        throw std::length_error("位串过长");
    }
    // 检查低位补齐零
    if(pad>0&&(bytes.back()&((1u<<pad)-1u))!=0){
        throw std::invalid_argument("低位补齐位非零");
    }
    bits.reserve(bytes.size()*8);
    for(Byte b:bytes){
        for(int i=7;i>=0;--i){
            bits.push_back(((b>>i)&1)?'1':'0');
        }
    }
    if(pad>0){
        bits.erase(bits.size()-pad);
    }
    return bits;
}
}
