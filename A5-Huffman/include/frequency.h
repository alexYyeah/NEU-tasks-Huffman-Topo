#pragma once
#include <array>
#include <cstdint>
#include <vector>
namespace a5 {
using Byte = std::uint8_t;
using Bytes = std::vector<Byte>;
using FrequencyTable = std::array<std::uint64_t, 256>;
FrequencyTable count_frequency(const Bytes& data);
}
