#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace a5 {

    std::vector<std::uint8_t> textToBytes(
        const std::string& text
    );

    std::vector<std::uint8_t> readFile(
        const std::string& path
    );

    std::vector<std::uint8_t> generateRandomData(
        std::size_t length,
        const std::string& charset,
        std::optional<std::uint32_t> seed = std::nullopt
    );

}
