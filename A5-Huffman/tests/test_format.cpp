#include "codec.h"
#include "bit_stream.h"
#include "test_support.h"
#include <limits>

int main(){
    TempDir tmp("format ");
    auto path=tmp.file("sample.huf");
    const a5::Bytes sample={
        'H','U','F','1',1,7,0,0,0,0,0,0,0,3,0,
        65,4,0,0,0,0,0,0,0,66,2,0,0,0,0,0,0,0,
        67,1,0,0,0,0,0,0,0,0xF5,0
    };
    a5::compressBytes(a5::textToBytes("AAAABBC"),path);
    assert(sample.size()==44 && a5::readFile(path)==sample);
    a5::HufHeader h{};
    a5::Bytes payload;
    assert(a5::readHufFile(path,h,payload)=="AAAABBC");
    assert(h.pad==6 && h.dataSize==2 && h.freq[65]==4);
    const auto before=h;
    int n=0;
    auto reject=[&](a5::Bytes bytes){
        auto name=tmp.file(std::to_string(n++));
        a5::writeFile(name,bytes);
        expect<std::invalid_argument>([&]{a5::readHufFile(name,h,payload);});
        assert(h.freq==before.freq && h.pad==6 && h.dataSize==2);
        assert((payload==a5::Bytes{0xF5,0}));
        assert(!a5::inspectArchive(name).valid);
    };
    for(std::size_t i=0;i<sample.size();i++){
        reject(a5::Bytes(sample.begin(),sample.begin()+i));
    }
    auto change=[&](int index,a5::Byte value){
        auto bad=sample;
        bad[index]=value;
        reject(bad);
    };
    change(0,0); change(4,2); change(14,1); // Magic、版本、符号数
    change(24,65); change(16,0); change(5,8); change(23,255);
    change(43,1);  // 补齐位非零
    change(42,255); // 实际频率不符
    change(43,128); // 末尾码字不完整
    auto extra=sample;
    extra.push_back(0);
    reject(extra);
    auto large=sample;
    large[8]=1;
    auto big=tmp.file("big");
    a5::writeFile(big,large);
    expect<std::length_error>([&]{a5::readHufFile(big,h,payload);});
    assert(h.freq==before.freq && payload.size()==2);
    auto one=tmp.file("single.huf");
    a5::compressBytes({65},one);
    auto badSingle=a5::readFile(one);
    badSingle.back()=128;
    reject(badSingle);
    auto out=tmp.file("bad.huf");
    h.dataSize=3;
    expect<std::invalid_argument>([&]{a5::writeHufFile(out,h,payload);});
    h=before;
    h.pad=8;
    expect<std::invalid_argument>([&]{a5::writeHufFile(out,h,payload);});
    h.pad=5;
    expect<std::invalid_argument>([&]{a5::writeHufFile(out,h,payload);});
    h=before;
    // 沿用旧载荷，即使长度与补位一致也要拒绝频率不匹配的包
    h.freq[65]=6; h.freq[66]=1;
    expect<std::invalid_argument>([&]{a5::writeHufFile(out,h,payload);});
    h.freq[0]=std::numeric_limits<std::uint64_t>::max();
    expect<std::overflow_error>([&]{a5::writeHufFile(out,h,payload);});
    assert(!std::filesystem::exists(out));
    expect<std::invalid_argument>([]{a5::BytesToBitString({0},-1);});
    expect<std::invalid_argument>([]{a5::BytesToBitString({},1);});
    expect<std::invalid_argument>([]{int pad=0; a5::BitStringToBytes("02",pad);});
    a5::Bytes le;
    std::size_t pos=0;
    const auto top=std::numeric_limits<std::uint64_t>::max();
    a5::huf1::appendLE(le,top,8);
    assert(a5::huf1::readLE(le,pos,8)==top && pos==8);
    expect<std::out_of_range>([&]{a5::huf1::readLE(le,pos,1);});
    expect<std::overflow_error>([&]{a5::huf1::appendLE(le,256,1);});
    assert(pos==8 && le.size()==8);
}
