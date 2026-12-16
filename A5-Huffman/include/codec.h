#pragma once
#include <string>
#include <cstdint>
#include "file_format.h"
#include "input.h"
namespace a5 {
void compressBytes(const Bytes& bytes,const std::string& hufPath);
//  srcPath 压缩成 hufPath
bool compress(const std::string& srcPath, const std::string& hufPath);
bool recompress(const std::string& srcPath,const std::string& hufPath);
// 把 hufPath 解压还原到 outPath
bool decompress(const std::string& hufPath, const std::string& outPath);

// 模块7用：读取压缩包信息（不解压）
struct ArchiveInfo {
    bool valid;
    a5::HufHeader header;          // 改用乙的 HufHeader
    std::uint64_t fileSize;
    std::uint64_t originalSize;
    double   ratio;
    ArchiveInfo():valid(false),fileSize(0),originalSize(0),ratio(0.0){}
};
ArchiveInfo inspectArchive(const std::string& hufPath);
}
