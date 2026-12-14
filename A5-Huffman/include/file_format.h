
#pragma once

#include "codec.h"

#include <string>

namespace a5 {

    // 二进制文件写入
    void writeFile(
        const std::string& path,
        const Bytes& data
    );

    // 检查压缩数据的基础合法性
    // 不合法时抛出异常
    void validateCompressedData(
        const CompressedData& data
    );

}
