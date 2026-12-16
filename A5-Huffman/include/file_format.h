
#pragma once

#include "frequency.h"
#include <cstddef>
#include <cstdint>
#include <string>

namespace a5 {

    // A04：已有的普通文件写入函数
    void writeFile(
        const std::string& path,
        const Bytes& data
    );

    // A07：兼容甲的压缩数据接口
    struct HufHeader {
        FrequencyTable freq{};
        int pad{};
        std::uint64_t dataSize{};
    };

    // A09：写入 HUF1 压缩包
    void writeHufFile(
        const std::string& path,
        const HufHeader& header,
        const Bytes& payload
    );

    // A10：读取 HUF1 压缩包
    // 校验通过后返回已译码的原文，避免解压时再次遍历位串
    std::string readHufFile(
        const std::string& path,
        HufHeader& header,
        Bytes& payload
    );

    namespace huf1 {

        // A08：小端整数序列化
        void appendLE(
            Bytes& output,
            std::uint64_t value,
            std::size_t width
        );

        // A08：小端整数反序列化
        std::uint64_t readLE(
            const Bytes& input,
            std::size_t& pos,
            std::size_t width
        );

    }

}
