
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
