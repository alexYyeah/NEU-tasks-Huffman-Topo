
#pragma once

#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace a5 {

    // A04：保留原有文件写入函数
    void writeFile(
        const std::string& path,
        const std::vector<std::uint8_t>& data
    );

    // 兼容甲的压缩数据接口
    struct HufHeader {
        std::array<int, 256> freq{};

        int pad{};

        std::uint64_t dataSize{};
    };

    // A09：写入 HUF1 压缩包
    void writeHufFile(
        const std::string& path,
        const HufHeader& header,
        const std::vector<std::uint8_t>& payload,
        bool overwrite = false
    );

    // A10：读取 HUF1 压缩包
    void readHufFile(
        const std::string& path,
        HufHeader& header,
        std::vector<std::uint8_t>& payload
    );

}
