#pragma once

#include <vector>
#include <string>
#include <cstdint>
#include <cstddef>

namespace a5{
    std::vector<std::uint8_t> textToBytes(
        const std::string& text
    );

    std::vector<std::uint8_t> readFile(
        const std::string& path
    );

    std::vector<std::uint8_t> generateRandomData(
        const std::string& charset
    );
}
