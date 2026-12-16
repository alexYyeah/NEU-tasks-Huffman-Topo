#include "query.h"
#include <exception>

namespace a5 {

// ========== 模块7辅助：查压缩包信息 ==========
ArchiveInfo inspectArchive(const std::string& hufPath){
    ArchiveInfo info;
    a5::HufHeader header;
    Bytes packBytes;
    try{
        a5::readHufFile(hufPath,header,packBytes);  // 模块6：统一读头，自带校验
    }catch(const std::exception&){
        return info;                                // 读失败，valid 保持 false
    }
    info.header=header;

    std::uint64_t orig=0;
    int count=0;
    for(int i=0;i<256;i++){
        orig+=info.header.freq[i];
        if(info.header.freq[i]){count++;}
    }
    info.originalSize=orig;
    info.fileSize=15+9*count+info.header.dataSize;
    info.ratio=orig?(double)info.fileSize/orig:0.0;
    // A10 checks exact length; these are the validated snapshot's bytes.
    info.valid=true;
    return info;
}

ArchiveInfo query_archive_info(const std::string& hufPath){
    return inspectArchive(hufPath);
}
}
