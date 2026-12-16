
#include "file_format.h"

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

