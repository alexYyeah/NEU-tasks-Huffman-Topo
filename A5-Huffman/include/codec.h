#pragma once
#include "file_format.h"
namespace a5 {
struct ArchiveInfo {
    bool valid{};
    HufHeader header{};
    std::uint64_t fileSize{};
    std::uint64_t originalSize{};
    double ratio{};
};
ArchiveInfo inspectArchive(const std::string& hufPath);
}
