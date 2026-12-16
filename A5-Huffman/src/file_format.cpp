
#include "file_format.h"
#include "huffman.h"
#include "input.h"
#include "bit_stream.h"

#include <filesystem>
#include <cstdio>
#include <limits>
#include <stdexcept>

namespace a5 {

    // 二进制文件写入模块
    void writeFile(
        const std::string& path,
        const Bytes& data
    ) {
        // 1. 检查输出路径
        if (path.empty() || path.find('\0') != std::string::npos) {
            throw std::invalid_argument(
                "输出路径为空或含空字符"
            );
        }

        // 2. 检查目标文件是否已经存在
        const auto target = std::filesystem::u8path(path);
        if (std::filesystem::exists(
                std::filesystem::symlink_status(target)
            )) {
            throw std::runtime_error(
                "输出路径已存在: " + path
            );
        }

        // 3. 以二进制模式打开输出文件
        // x 使检查后才出现的同名文件也不会被截断
#ifdef _WIN32
        auto file = _wfopen(target.c_str(), L"wbx");
#else
        auto file = std::fopen(target.c_str(), "wbx");
#endif

        if (!file) {
            throw std::runtime_error(
                "无法打开输出文件: " + path
            );
        }

        // 4. 批量写入字节
        if (!data.empty()) {
            const auto written = std::fwrite(
                data.data(), 1, data.size(), file
            );

            // 5. 检查写入结果
            if (written != data.size()) {
                std::fclose(file);
                throw std::runtime_error(
                    "文件写入失败: " + path
                );
            }
        }

        // 6. 关闭文件
        const int status = std::fclose(file);

        // 7. 检查最终状态
        if (status != 0) {
            throw std::runtime_error(
                "文件关闭失败: " + path
            );
        }
    }

}


namespace a5::huf1 {

    // 小端整数序列化
    void appendLE(
        Bytes& output,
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

            // 3. 追加到字节数组
            output.push_back(byte);
        }
    }

    // 小端整数反序列化
    std::uint64_t readLE(
        const Bytes& input,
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

        // 3. 将每个字节放回正确的位置
        for (std::size_t i = 0; i < width; ++i) {
            value |=
                static_cast<std::uint64_t>(
                    input[pos + i]
                ) << (8 * i);
        }

        // 4. 更新读取游标
        pos += width;

        // 5. 返回还原后的整数
        return value;
    }

}


namespace a5 {

// 读写两端共用同一棵树的建树规则和载荷检查
static std::string checkPayload(
    const FrequencyTable& freq,
    const Bytes& payload,
    int& pad
) {
    // 4. 调用甲的算法重建码表
    auto tree =
        BuildHuffmanT(freq);          // 用频率表重建同一棵树

    CodeTable codes{};

    GenCode(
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

        const auto f = freq[i];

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

    if (payload.size() != expectedBytes) {
        throw std::invalid_argument("载荷长度错误");
    }

    // 7. 检查实际补齐位是否全部为零
    const auto bits = BytesToBitString(payload, expectedPad);

    // 8. 检查单符号载荷、非法路径和实际解码频率
    auto text = DeCode(bits, tree);
    FrequencyTable actual{};
    CountFrequence(text, actual);
    if (actual != freq) {
        throw std::invalid_argument("解码频率与频率表不符");
    }

    pad = expectedPad;
    return text;
}

void writeHufFile(
    const std::string& path,
    const HufHeader& header,
    const Bytes& payload
) {
    // 1. 保留 A04 的禁止覆盖策略
    // 2. 检查频率，计算原始大小和符号数量
    std::uint64_t total = 0;
    std::uint16_t symbolCount = 0;

    for (auto f : header.freq) {
        if (
            f > std::numeric_limits<std::uint64_t>::max()
                - total
        ) {
            throw std::overflow_error(
                "频率非法或总和过大"
            );
        }

        total += f;

        if (f != 0) {
            ++symbolCount;
        }
    }

    const auto originalSize = total;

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

    checkFileSize(originalSize);
    int pad = 0;
    checkPayload(header.freq, payload, pad);
    if (header.pad != pad) {
        throw std::invalid_argument("pad 与码长不符");
    }

    // 9. 提前分配输出空间
    Bytes output;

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
            header.freq[i],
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

std::string readHufFile(
    const std::string& path,
    HufHeader& header,
    Bytes& payload
) {
    // 1. 读取文件并检查固定文件头
    // 最优前缀码不会比固定 8 位编码更长，另加最大稀疏表
    const auto bytes = readFile(path, maxRawBytes + 15 + 9 * 256);

    if (bytes.size() < 15) {
        throw std::invalid_argument(
            "固定文件头截断"
        );
    }

    if (
        bytes[0] != 0x48 ||
        bytes[1] != 0x55 ||
        bytes[2] != 0x46 ||
        bytes[3] != 0x31
    ) {
        throw std::invalid_argument(
            "Magic 不是 HUF1"
        );
    }

    // 2. 读取固定字段
    std::size_t pos = 4;

    if (huf1::readLE(bytes, pos, 1) != 1) {
        throw std::invalid_argument(
            "不支持的版本"
        );
    }

    const auto originalSize =
        huf1::readLE(bytes, pos, 8);

    const auto symbolCount =
        huf1::readLE(bytes, pos, 2);

    checkFileSize(originalSize);
    if (
        symbolCount > 256 ||
        symbolCount >
        (bytes.size() - pos) / 9
    ) {
        throw std::invalid_argument(
            "频率表截断"
        );
    }

    // 3. 在临时对象中恢复频率表
    HufHeader temp{};

    std::uint64_t total = 0;

    for (
        std::size_t i = 0;
        i < symbolCount;
        ++i
    ) {
        const auto symbol =
            huf1::readLE(bytes, pos, 1);

        const auto frequency =
            huf1::readLE(bytes, pos, 8);

        if (temp.freq[symbol] != 0) {
            throw std::invalid_argument(
                "重复符号"
            );
        }

        if (
            frequency == 0 ||
            frequency > originalSize - total
        ) {
            throw std::invalid_argument(
                "频率非法或总和超出原始大小"
            );
        }

        temp.freq[symbol] = frequency;

        total += frequency;
    }

    if (total != originalSize) {
        throw std::invalid_argument(
            "频率总和不等于原始大小"
        );
    }

    // 4. 提取载荷，复用甲的算法重建哈夫曼树并恢复 pad
    using Difference =
        Bytes::difference_type;

    Bytes tempPayload(
        bytes.begin() +
            static_cast<Difference>(pos),
        bytes.end()
    );

    temp.dataSize = tempPayload.size();
    auto text = checkPayload(temp.freq, tempPayload, temp.pad);

    // 所有检查通过后再提交最终结果
    header = temp;

    payload.swap(tempPayload);
    return text;
}

}
