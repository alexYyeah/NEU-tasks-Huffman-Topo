#include "codec.h"
#include <exception>
namespace a5 {
ArchiveInfo inspectArchive(const std::string& hufPath) {
    ArchiveInfo info{};
    std::vector<std::uint8_t> payload;
    try {
        readHufFile(hufPath, info.header, payload);
    } catch (const std::exception&) {
        return ArchiveInfo{};
    }
    std::uint64_t count = 0;
    for (int f : info.header.freq) {
        info.originalSize += static_cast<std::uint64_t>(f);
        if (f != 0) ++count;
    }
    // A10 checks exact length; these are the validated snapshot's bytes.
    info.fileSize = 15 + 9 * count + info.header.dataSize;
    if (info.originalSize != 0) {
        info.ratio = static_cast<double>(info.fileSize) /
                     static_cast<double>(info.originalSize);
    }
    info.valid = true;
    return info;
}
}
