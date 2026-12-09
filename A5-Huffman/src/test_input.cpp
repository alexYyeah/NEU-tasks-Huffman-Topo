//测试
#include <cassert>
#include <iostream>
#include <vector>
#include <cstdint>

#include "input.h"

int main() {
    // 测试一：普通文本
    const auto data = a5::textToBytes("AAAABBC");

    const std::vector<std::uint8_t> expected = {
        65, 65, 65, 65, 66, 66, 67
    };

    assert(data == expected);

    // 测试二：空文本
    assert(a5::textToBytes("").empty());

    // 测试三：包含空格
    const auto spaces = a5::textToBytes("A B");

    assert(spaces.size() == 3);
    assert(spaces[1] == 32);

    std::cout << "All input tests passed!\n";

    return 0;
}
