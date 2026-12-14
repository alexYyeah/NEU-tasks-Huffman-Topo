
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace a5 {

    // 将字节数组写入文件
    // 禁止覆盖已有文件
    void writeFile(
        const std::string& path,
        const std::vector<std::uint8_t>& data
    );

}
