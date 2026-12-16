#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include "frequency.h"
#include <limits>

namespace a5 {

    // A12 应用层原始数据上限，HUF1 字段仍为 64 位
    inline constexpr std::size_t maxRawBytes = 4 * 1024 * 1024;

    void checkFileSize(
        std::uintmax_t size,
        std::uintmax_t limit = maxRawBytes
    );

    Bytes textToBytes(
        const std::string& text
    );

    Bytes readFile(
        const std::string& path,
        std::uintmax_t limit = std::numeric_limits<std::uintmax_t>::max()
    );

    Bytes generateRandomData(
        std::size_t length,
        const std::string& charset,
        std::optional<std::uint32_t> seed = std::nullopt
    );

}
