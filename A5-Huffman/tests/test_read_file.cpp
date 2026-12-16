
#include "input.h"
#include "codec.h"

#include <cassert>
#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>
#include <string>
#include <stdexcept>
#include <filesystem>

// 测试辅助函数：生成指定字节内容的文件
void createTestFile(
    const std::string& path,
    const std::vector<std::uint8_t>& bytes
) {
    std::ofstream file(
        path,
        std::ios::binary
    );

    if (!file) {
        throw std::runtime_error("测试文件创建失败");
    }

    if (!bytes.empty()) {
        file.write(
            reinterpret_cast<const char*>(
                bytes.data()
            ),
            static_cast<std::streamsize>(
                bytes.size()
            )
        );
    }

    file.close();

    if (!file) {
        throw std::runtime_error("测试文件写入失败");
    }
}

int main() {
    const std::string dir = "a03_test_files";

    // 避免覆盖已有的同名目录或文件
    if (!std::filesystem::create_directory(dir)) {
        std::cerr << "测试目录已存在，请检查后重试\n";
        return 1;
    }

    // 测试一：普通文本 AAAABBC
    const std::vector<std::uint8_t> text = {
        65, 65, 65, 65, 66, 66, 67
    };

    createTestFile(dir + "/text.txt", text);

    assert(
        a5::readFile(dir + "/text.txt") == text
    );

    std::cout << "[PASS] TXT 文件\n";

    // 测试二：空格、回车、换行
    const std::vector<std::uint8_t> spaces = {
        0x41, 0x20, 0x42, 0x0D, 0x0A, 0x43
    };

    createTestFile(dir + "/spaces.txt", spaces);

    assert(
        a5::readFile(dir + "/spaces.txt") == spaces
    );

    std::cout << "[PASS] 空格与换行\n";

    // 测试三：全部 256 种字节
    std::vector<std::uint8_t> binary;

    for (int i = 0; i < 256; ++i) {
        binary.push_back(
            static_cast<std::uint8_t>(i)
        );
    }

    createTestFile(dir + "/binary.bin", binary);

    assert(
        a5::readFile(dir + "/binary.bin") == binary
    );

    std::cout << "[PASS] 全部 256 种字节\n";

    // 测试四：1×1 红色 BMP 图片
    const std::vector<std::uint8_t> bmp = {
        // 14 字节 BMP 文件头
        0x42, 0x4D,
        0x3A, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x36, 0x00, 0x00, 0x00,

        // 40 字节 DIB 信息头
        0x28, 0x00, 0x00, 0x00,
        0x01, 0x00, 0x00, 0x00,
        0x01, 0x00, 0x00, 0x00,
        0x01, 0x00,
        0x18, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x04, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,

        // 红色像素 BGR + 行填充
        0x00, 0x00, 0xFF, 0x00
    };

    assert(bmp.size() == 58);

    createTestFile(dir + "/red.bmp", bmp);

    assert(
        a5::readFile(dir + "/red.bmp") == bmp
    );

    assert(a5::compress(dir + "/red.bmp", dir + "/red.huf"));
    assert(a5::decompress(dir + "/red.huf", dir + "/restored.bmp"));
    assert(a5::readFile(dir + "/restored.bmp") == bmp);

    std::cout << "[PASS] BMP 图片\n";

    // 测试五：空文件
    createTestFile(dir + "/empty.txt", {});

    assert(
        a5::readFile(dir + "/empty.txt").empty()
    );

    std::cout << "[PASS] 空文件\n";

    // 测试六：不存在的文件
    bool caught = false;

    try {
        a5::readFile(dir + "/missing.txt");
    } catch (const std::runtime_error&) {
        caught = true;
    }

    assert(caught);

    std::cout << "[PASS] 不存在的文件\n";

    // 测试成功后清理生成的文件
    for (const char* name : {
        "text.txt",
        "spaces.txt",
        "binary.bin",
        "red.bmp",
        "red.huf",
        "restored.bmp",
        "empty.txt"
    }) {
        std::filesystem::remove(
            dir + "/" + name
        );
    }

    std::filesystem::remove(dir);

    std::cout << "\nAll readFile tests passed!\n";

    return 0;
}
