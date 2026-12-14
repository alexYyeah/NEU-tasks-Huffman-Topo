
#pragma once

#include "frequency.h"

namespace a5 {

    // 哈夫曼压缩结果
    struct CompressedData {
        std::uint64_t originalSize{};

        FrequencyTable frequencies{};

        Bytes payload;
    };

    // 压缩原始字节数据
    CompressedData compress(
        const Bytes& data
    );

    // 解压并还原原始字节数据
    Bytes decompress(
        const CompressedData& compressed
    );

}
