#include "aux_output.h"
#include "query.h"
#include <charconv>
#include <filesystem>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

namespace {

#ifdef _WIN32
// 菜单和输入使用 UTF-8，退出时恢复原控制台设置
struct ConsoleEncoding {
    UINT input = GetConsoleCP();
    UINT output = GetConsoleOutputCP();

    ConsoleEncoding() {
        if (input) SetConsoleCP(CP_UTF8);
        if (output) SetConsoleOutputCP(CP_UTF8);
    }

    ~ConsoleEncoding() {
        std::cout.flush();
        if (input) SetConsoleCP(input);
        if (output) SetConsoleOutputCP(output);
    }
};
#endif

struct EndInput {};

struct Model {
    bool loaded{};
    a5::FrequencyTable freq{};
    a5::CodeTable codes{};
    a5::HuffmanTree tree{};
};

void printMenu() {
    std::cout
        << "\n========== A5 哈夫曼压缩 ==========\n"
        << "  1. 输入文本并压缩    2. 压缩已有文件\n"
        << "  3. 随机生成并压缩    4. 解压文件\n"
        << "  5. 加载压缩包并查看信息\n"
        << "  6. 查询指定字节      7. 保存码表\n"
        << "  8. 修改内存频率      9. 列出全部编码\n"
        << "  0. 退出\n"
        << "使用 6–9 前，请先选 5 加载压缩包。\n";
}

std::string ask(const char* prompt) {
    std::cout << prompt;
    std::string line;
    char c;
    while (std::cin.get(c) && c != '\n') {
        if (line.size() == a5::maxRawBytes) {
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            throw std::length_error("输入超过 4 MiB，请缩短后重试。");
        }
        line.push_back(c);
    }
    if (!std::cin && line.empty()) {
        throw EndInput{};
    }
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
    if (line.find('\0') != std::string::npos) {
        throw std::invalid_argument("输入中含有空字符，请重新输入。");
    }
    return line;
}

std::uint64_t number(
    const char* prompt, std::uint64_t limit
) {
    const auto line = ask(prompt);
    const auto end = line.data() + line.size();
    std::uint64_t value{};
    const auto result = std::from_chars(
        line.data(), end, value
    );
    if (result.ec != std::errc{} ||
        result.ptr != end || value > limit) {
        throw std::invalid_argument(
            "请输入 0 到 " + std::to_string(limit) + " 之间的十进制整数。"
        );
    }
    return value;
}

a5::Byte symbol() {
    return static_cast<a5::Byte>(
        number("输入十进制字节值（0–255，例如 A 输入 65，空格输入 32）：", 255)
    );
}

void requireModel(const Model& model) {
    if (!model.loaded) {
        throw std::logic_error("请先选择 5 加载压缩包，再查询或修改码表。");
    }
}

void printRow(const a5::QueryResult& row) {
    std::cout << "字节 " << static_cast<unsigned>(row.ch)
              << "  频率 " << row.frequency
              << "  编码 " << row.code
              << "  码长 " << row.code.size() << '\n';
}

void loadModel(Model& model) {
    const auto info = a5::query_archive_info(
        ask("输入已有压缩包路径（例如 sample.huf）：")
    );
    if (!info.valid) {
        throw std::runtime_error("加载失败，请检查路径、HUF1 格式及原文大小。原模型未改变。");
    }

    // 读包和重建都成功以后才替换上一次的模型
    Model next{};
    next.freq = info.header.freq;
    next.codes = a5::rebuildCodeTable(next.freq, next.tree);
    next.loaded = true;
    model = std::move(next);

    std::cout << "原文大小：" << info.originalSize
              << " 字节，压缩包大小：" << info.fileSize
              << " 字节，压缩率（包大小 / 原文大小）：";
    if (info.originalSize == 0) {
        std::cout << "N/A\n";
    } else {
        std::cout << info.ratio * 100 << "%\n";
    }
}

void updateModel(Model& model) {
    requireModel(model);
    const auto ch = symbol();
    std::cout << "当前频率为 " << model.freq[ch]
              << "。本次修改只影响内存中的码表。\n";
    const auto op = number("选择操作（1 设置  2 增加  3 减少）：", 3);
    if (op == 0) {
        throw std::invalid_argument("请选择 1、2 或 3。");
    }
    const auto value = number(
        op == 1 ? "输入新频率（0 表示移除该字节）：" :
        op == 2 ? "输入要增加的次数（例如 3）：" :
                  "输入要减少的次数（不能超过当前频率）：",
        std::numeric_limits<std::uint64_t>::max()
    );
    a5::UpdateResult result;
    if (op == 1) {
        result = a5::update_frequency(model.freq, ch, value, model.tree);
    } else if (op == 2) {
        result = a5::increment_frequency(model.freq, ch, value, model.tree);
    } else {
        result = a5::decrement_frequency(model.freq, ch, value, model.tree);
    }
    model.freq = result.frequencies;
    model.codes = std::move(result.codes);
    std::cout << (result.changed ? "频率已更新" : "频率未改变")
              << "，当前频率为 " << model.freq[ch] << "，原压缩包未改变。\n";
}

}

void run_menu() {
#ifdef _WIN32
    ConsoleEncoding encoding;
#endif
    Model model{};
    std::error_code ec;
    const auto dir = std::filesystem::current_path(ec);
    if (!ec) {
        std::cout << "当前工作目录：" << dir.u8string() << '\n';
    }
    std::cout
        << "每次输入一项，按回车确认。原文最多 4 MiB。\n"
        << "路径可含空格，无需引号。只填文件名时使用当前目录。\n"
        << "请为输出指定新文件名，已有文件不会被覆盖。\n";

    while (true) {
        printMenu();

        try {
            const auto choice =
                number("请输入菜单编号（0–9）：", 9);

            switch (choice) {

                // 退出
                case 0:
                    return;

                // 人工输入
                case 1: {
                    const auto text =
                        ask("输入一行原文（例如 AAAABBC，直接回车表示空文本）：");

                    const auto path =
                        ask("输入新压缩包路径（例如 sample.huf）：");

                    if (
                        text.size() >
                        a5::maxRawBytes
                    ) {
                        throw std::length_error(
                            "原文超过 4 MiB。"
                        );
                    }

                    a5::compressBytes(
                        a5::textToBytes(text),
                        path
                    );

                    std::cout << "压缩完成：" << path << "\n";

                    break;
                }

                // 文件输入
                case 2: {
                    const auto source =
                        ask("输入原文件路径（例如 input.txt 或 image.bmp）：");

                    const auto path =
                        ask("输入新压缩包路径（例如 sample.huf）：");

                    if (
                        a5::compress(source, path)
                    ) {
                        std::cout << "压缩完成：" << path << "\n";
                    }

                    break;
                }

                // 随机输入
                case 3: {
                    const auto n = number(
                        "输入随机数据长度（0–4194304 字节）：",
                        a5::maxRawBytes
                    );

                    const auto charset =
                        ask("输入非空字符池（例如 ABC123，将从中随机抽取字节）：");

                    const auto path =
                        ask("输入新压缩包路径（例如 sample.huf）：");

                    const auto data =
                        a5::generateRandomData(
                            static_cast<
                                std::size_t
                            >(n),
                            charset
                        );

                    a5::compressBytes(
                        data,
                        path
                    );

                    std::cout << "压缩完成：" << path << "\n";

                    break;
                }

                // 解压
                case 4: {
                    const auto path =
                        ask("输入已有压缩包路径（例如 sample.huf）：");

                    const auto output =
                        ask("输入还原文件的新路径（例如 restored.txt，请保留原文件扩展名）：");

                    if (
                        a5::decompress(path, output)
                    ) {
                        std::cout
                            << "解压完成：" << output << "\n";
                    }

                    break;
                }

                // 加载压缩包信息
                case 5:
                    loadModel(model);
                    break;

                // 查询指定字节
                case 6: {
                    requireModel(model);

                    const auto row = a5::query(
                        model.freq,
                        model.codes,
                        symbol()
                    );

                    if (row) {
                        printRow(*row);
                    } else {
                        std::cout
                            << "该字节在当前码表中没有编码。\n";
                    }

                    break;
                }

                // 保存码表
                case 7: {
                    requireModel(model);

                    a5::saveCodeTable(
                        ask("输入码表的新文件路径（例如 codes.txt）："),
                        model.freq,
                        model.codes
                    );

                    std::cout
                        << "码表已保存。\n";

                    break;
                }

                // 更新频率模型
                case 8:
                    updateModel(model);
                    break;

                // 查询全部符号
                case 9: {
                    requireModel(model);

                    if (model.tree.root == -1) {
                        std::cout << "当前码表为空。\n";
                    }
                    for (const auto& row :
                        a5::query_all(
                            model.freq,
                            model.codes
                        )
                    ) {
                        printRow(row);
                    }

                    break;
                }
            }

        } catch (const EndInput&) {
            std::cout << "输入结束，程序已退出。\n";

            return;

        } catch (const std::exception& e) {
            std::cout
                << "操作失败："
                << e.what()
                << '\n';
        }
    }
}
