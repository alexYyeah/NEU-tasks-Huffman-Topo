
#include "file_format.h"
#include "huffman_legacy.h"

#include <filesystem>
#include <fstream>
#include <limits>
#include <stdexcept>

namespace a5 {

    // 二进制文件写入模块
    void writeFile(
        const std::string& path,
        const std::vector<std::uint8_t>& data
    ) {
        // 1. 检查输出路径
        if (path.empty()) {
            throw std::invalid_argument(
                "输出路径不能为空"
            );
        }

        // 2. 检查数据大小是否超出可表示范围
        if (
            static_cast<std::uintmax_t>(data.size()) >
            static_cast<std::uintmax_t>(
                std::numeric_limits<
                    std::streamsize
                >::max()
            )
        ) {
            throw std::length_error(
                "待写入的数据过大"
            );
        }

        // 3. 检查目标文件是否已经存在
        if (std::filesystem::exists(
                std::filesystem::symlink_status(path)
            )) {
            throw std::runtime_error(
                "输出路径已存在: " + path
            );
        }

        // 4. 以二进制模式打开输出文件
        std::ofstream file(
            path,
            std::ios::binary | std::ios::trunc
        );

        if (!file) {
            throw std::runtime_error(
                "无法打开输出文件: " + path
            );
        }

        // 5. 批量写入字节
        if (!data.empty()) {
            file.write(
                reinterpret_cast<const char*>(
                    data.data()
                ),
                static_cast<std::streamsize>(
                    data.size()
                )
            );

            // 6. 检查写入结果
            if (!file) {
                throw std::runtime_error(
                    "文件写入失败: " + path
                );
            }
        }

        // 7. 关闭文件
        file.close();

        // 8. 检查最终状态
        if (!file) {
            throw std::runtime_error(
                "文件关闭失败: " + path
            );
        }
    }

}


namespace a5::huf1 {

    // 小端整数序列化
    void appendLE(
        std::vector<std::uint8_t>& output,
        std::uint64_t value,
        std::size_t width
    ) {
        // 1. 检查字段宽度
        if (width == 0 || width > 8) {
            throw std::invalid_argument(
                "非法整数宽度"
            );
        }

        // 2. 检查整数能否完整存入字段
        if (
            width < 8 &&
            (value >> (8 * width)) != 0
        ) {
            throw std::overflow_error(
                "整数超出字段宽度"
            );
        }

        // 3. 从低位到高位逐个提取字节
        for (std::size_t i = 0; i < width; ++i) {
            const auto byte =
                static_cast<std::uint8_t>(
                    (value >> (8 * i)) & 0xFFu
                );

            // 4. 追加到字节数组
            output.push_back(byte);
        }
    }

    // 小端整数反序列化
    std::uint64_t readLE(
        const std::vector<std::uint8_t>& input,
        std::size_t& pos,
        std::size_t width
    ) {
        // 1. 检查字段宽度
        if (width == 0 || width > 8) {
            throw std::invalid_argument(
                "非法整数宽度"
            );
        }

        // 2. 检查读取范围
        if (
            pos > input.size() ||
            width > input.size() - pos
        ) {
            throw std::out_of_range(
                "整数读取越界"
            );
        }

        // 3. 初始化结果
        std::uint64_t value = 0;

        // 4. 将每个字节放回正确的位置
        for (std::size_t i = 0; i < width; ++i) {
            value |=
                static_cast<std::uint64_t>(
                    input[pos + i]
                ) << (8 * i);
        }

        // 5. 更新读取游标
        pos += width;

        // 6. 返回还原后的整数
        return value;
    }

}


namespace a5 {

void writeHufFile(
    const std::string& path,
    const HufHeader& header,
    const std::vector<std::uint8_t>& payload,
    bool overwrite
) {
    // 1. 保留 A04 的禁止覆盖策略
    if (overwrite) {
        throw std::invalid_argument(
            "暂不支持覆盖文件"
        );
    }

    // 2. 检查频率，计算原始大小和符号数量
    int total = 0;
    std::uint16_t symbolCount = 0;

    for (int f : header.freq) {
        if (
            f < 0 ||
            f > std::numeric_limits<int>::max()
                - total
        ) {
            throw std::invalid_argument(
                "频率非法或总和过大"
            );
        }

        total += f;

        if (f != 0) {
            ++symbolCount;
        }
    }

    const auto originalSize =
        static_cast<std::uint64_t>(total);

    // 3. 检查 pad 和实际载荷大小
    if (header.pad < 0 || header.pad > 7) {
        throw std::invalid_argument(
            "pad 超出范围"
        );
    }

    if (header.dataSize != payload.size()) {
        throw std::invalid_argument(
            "dataSize 与载荷不一致"
        );
    }

    // 4. 调用甲的算法重建码表
    auto freq = header.freq;

    auto tree =
        legacy::BuildHuffmanT(freq.data());

    std::string codes[256]{};

    legacy::GenCode(
        tree, tree.root, "", codes
    );

    // 5. 计算预期有效编码位数
    std::uint64_t validBits = 0;

    for (
        std::size_t i = 0;
        i < freq.size();
        ++i
    ) {
        if (freq[i] == 0) {
            continue;
        }

        const auto f =
            static_cast<std::uint64_t>(
                freq[i]
            );

        const auto length =
            static_cast<std::uint64_t>(
                codes[i].size()
            );

        if (length == 0) {
            throw std::logic_error(
                "缺少哈夫曼编码"
            );
        }

        if (
            f >
            (
                std::numeric_limits<
                    std::uint64_t
                >::max() - validBits
            ) / length
        ) {
            throw std::overflow_error(
                "编码位数过大"
            );
        }

        validBits += f * length;
    }

    // 6. 检查预期载荷长度和补齐位数
    const auto expectedBytes =
        validBits / 8 +
        (validBits % 8 != 0);

    const auto expectedPad =
        static_cast<int>(
            (8 - validBits % 8) % 8
        );

    if (
        header.dataSize != expectedBytes ||
        header.pad != expectedPad
    ) {
        throw std::invalid_argument(
            "载荷长度或 pad 与码长不符"
        );
    }

    // 7. 检查实际补齐位是否全部为零
    if (
        !payload.empty() &&
        header.pad != 0
    ) {
        const auto mask =
            (1u << header.pad) - 1u;

        if ((payload.back() & mask) != 0) {
            throw std::invalid_argument(
                "低位补齐位必须为零"
            );
        }
    }

    // 8. 检查单符号载荷
    if (symbolCount == 1) {
        for (std::uint8_t byte : payload) {
            if (byte != 0) {
                throw std::invalid_argument(
                    "单符号载荷必须全零"
                );
            }
        }
    }

    // 9. 提前分配输出空间
    std::vector<std::uint8_t> output;

    const std::size_t headerSize =
        15 + 9 * static_cast<std::size_t>(
            symbolCount
        );

    if (
        headerSize > output.max_size() ||
        payload.size() >
            output.max_size() - headerSize
    ) {
        throw std::length_error(
            "压缩包过大"
        );
    }

    output.reserve(
        headerSize + payload.size()
    );

    // 10. 写入 Magic
    output.insert(
        output.end(),
        {0x48, 0x55, 0x46, 0x31}
    );

    // 11. 写入固定文件头
    huf1::appendLE(output, 1, 1);

    huf1::appendLE(
        output, originalSize, 8
    );

    huf1::appendLE(
        output, symbolCount, 2
    );

    // 12. 写入稀疏频率表
    for (
        std::size_t i = 0;
        i < header.freq.size();
        ++i
    ) {
        if (header.freq[i] == 0) {
            continue;
        }

        huf1::appendLE(output, i, 1);

        huf1::appendLE(
            output,
            static_cast<std::uint64_t>(
                header.freq[i]
            ),
            8
        );
    }

    // 13. 原样追加压缩载荷
    output.insert(
        output.end(),
        payload.begin(),
        payload.end()
    );

    // 14. 保存完整压缩包
    writeFile(path, output);
}

}
