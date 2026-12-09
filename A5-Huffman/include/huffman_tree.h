#pragma once
#include "frequency.h"
#include <array>
#include <string>
namespace a5 {
struct HTNode { std::uint64_t weight{}; int parent{}, lchild{}, rchild{}; Byte ch{}; };
using CodeTable = std::array<std::string, 256>;
class HuffmanTree {
public:
    void build(const FrequencyTable& frequencies);
    CodeTable codes() const;
private:
    std::array<HTNode, 512> nodes_{};
    int root_{};
};
}
