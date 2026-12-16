#include "codec.h"
#include <exception>
#include <filesystem>
#include <system_error>

namespace a5 {
using namespace std;

// ========== 模块7辅助：查压缩包信息 ==========
ArchiveInfo inspectArchive(const string& hufPath){
    ArchiveInfo info;
    a5::HufHeader header;
    vector<uint8_t> packBytes;
    try{
        a5::readHufFile(hufPath,header,packBytes);  // 模块6：统一读头，自带校验
    }catch(const exception&){
        return info;                                // 读失败，valid 保持 false
    }
    info.header=header;

    error_code ec;
    uintmax_t sz=filesystem::file_size(hufPath,ec);
    if(ec){return info;}
    info.fileSize=sz;

    uint64_t orig=0;
    int count=0;
    for(int i=0;i<256;i++){
        orig+=info.header.freq[i];
        if(info.header.freq[i]){count++;}
    }
    info.originalSize=orig;
    info.ratio=orig?(double)info.fileSize/orig:0.0;
    // A10 checks exact length; these are the validated snapshot's bytes.
    info.valid=(info.fileSize==15+9*count+info.header.dataSize);
    return info;
}

ArchiveInfo query_archive_info(const string& hufPath){
    return inspectArchive(hufPath);
}
}
