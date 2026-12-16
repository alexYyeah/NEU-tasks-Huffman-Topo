#include "aux_output.h"
#include "query.h"
#include "test_support.h"
#include <algorithm>

int main(){
    TempDir tmp("round trip ");
    int i=0;
    auto roundTrip=[&](const a5::Bytes& bytes){
        auto src=tmp.file("source "+std::to_string(i++)+".txt");
        auto path=src+".huf", out=src+".decoded";
        a5::writeFile(src,bytes);
        assert(a5::compress(src,path));
        auto info=a5::query_archive_info(path);
        assert(info.valid && info.originalSize==bytes.size());
        assert(info.fileSize==std::filesystem::file_size(path));
        if(bytes.empty()){
            assert(info.fileSize==15 && info.ratio==0);
        }else{
            assert(info.ratio==static_cast<double>(info.fileSize)/bytes.size());
        }
        assert(a5::decompress(path,out));
        assert(a5::readFile(out)==bytes);
        return path;
    };
    roundTrip({});
    roundTrip(a5::Bytes(17,255));
    roundTrip(a5::textToBytes("AAAABBC\nHello world!\r\n"));
    std::string pool;
    for(int i=0;i<256;++i){pool.push_back(static_cast<char>(i));}
    roundTrip(a5::generateRandomData(65536,pool,42));
    const auto all=roundTrip(a5::textToBytes(pool));
    auto original=a5::readFile(all);
    auto info=a5::inspectArchive(all);
    a5::HuffmanTree tree{};
    auto codes=a5::rebuildCodeTable(info.header.freq,tree);
    auto table=tmp.file("all codes.txt");
    a5::saveCodeTable(table,info.header.freq,codes);
    auto saved=a5::readFile(table);
    std::string text(saved.begin(),saved.end());
    assert(std::count(text.begin(),text.end(),'\n')==257);
    assert(text.find("0x00\t1\t00000000\t8")!=std::string::npos);
    assert(text.find("0xFF\t1\t11111111\t8")!=std::string::npos);
    expect<std::runtime_error>([&]{a5::saveCodeTable(table,info.header.freq,codes);});
    auto invalid=codes;
    invalid[0]="2";
    expect<std::invalid_argument>([&]{
        a5::saveCodeTable(tmp.file("bad.txt"),info.header.freq,invalid);
    });
    assert(!std::filesystem::exists(tmp.file("bad.txt")));
    assert(!a5::decompress(all,table) && a5::readFile(table)==saved);
    assert(!a5::recompress(table,all) && a5::readFile(all)==original);
    auto newFile=tmp.file("new.huf");
    assert(a5::recompress(table,newFile));
    assert(a5::inspectArchive(newFile).originalSize==saved.size());

    // 恰好 4 MiB，压缩包实际长度大于原文
    a5::Bytes limit(a5::maxRawBytes);
    for(std::size_t j=0;j<limit.size();++j){limit[j]=static_cast<a5::Byte>(j);}
    roundTrip(limit);
    limit.push_back(1);
    auto big=tmp.file("large.raw"), bad=tmp.file("not written");
    a5::writeFile(big,limit);
    assert(!a5::compress(big,bad));
    expect<std::length_error>([&]{a5::compressBytes(limit,bad);});
    expect<std::length_error>([&]{a5::generateRandomData(limit.size(),"a",1);});
    expect<std::length_error>([&]{a5::textToBytes(std::string(limit.size(),'x'));});
    assert(!std::filesystem::exists(bad));
    assert(!a5::inspectArchive(bad).valid);
}
