#include "aux_output.h"
#include "query.h"
#include <charconv>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>

namespace {

struct EndInput {};

struct Model {
    bool loaded{};
    a5::FrequencyTable freq{};
    a5::CodeTable codes{};
    a5::HuffmanTree tree{};
};

void printMenu() {
    std::cout
        << "\n1 Text   2 File   3 Random   4 Decompress\n"
        << "5 Load archive   6 Query byte   7 Save codes\n"
        << "8 Update model   9 List all   0 Exit\n";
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
            throw std::length_error("Line too long");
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
        throw std::invalid_argument("Invalid input");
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
        throw std::invalid_argument("Invalid number");
    }
    return value;
}

a5::Byte symbol() {
    return static_cast<a5::Byte>(
        number("Byte (0-255): ", 255)
    );
}

void requireModel(const Model& model) {
    if (!model.loaded) {
        throw std::logic_error("Load an archive first");
    }
}

void printRow(const a5::QueryResult& row) {
    std::cout << "Byte " << static_cast<unsigned>(row.ch)
              << " frequency " << row.frequency
              << " code " << row.code
              << " length " << row.code.size() << '\n';
}

void loadModel(Model& model) {
    const auto info = a5::query_archive_info(
        ask("Archive path: ")
    );
    if (!info.valid) {
        throw std::runtime_error("Cannot load archive");
    }

    // 读包和重建都成功以后才替换上一次的模型
    Model next{};
    next.freq = info.header.freq;
    next.codes = a5::rebuildCodeTable(next.freq, next.tree);
    next.loaded = true;
    model = std::move(next);

    std::cout << "Original bytes: " << info.originalSize
              << " Archive bytes: " << info.fileSize
              << " Ratio: ";
    if (info.originalSize == 0) {
        std::cout << "N/A\n";
    } else {
        std::cout << info.ratio * 100 << "%\n";
    }
}

void updateModel(Model& model) {
    requireModel(model);
    const auto ch = symbol();
    const auto op = number("1 Set  2 Add  3 Subtract: ", 3);
    if (op == 0) {
        throw std::invalid_argument("Invalid operation");
    }
    const auto value = number(
        "Value: ", std::numeric_limits<std::uint64_t>::max()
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
    std::cout << (result.changed ? "Model updated" : "No change")
              << " (archive unchanged)\n";
}

}

void run_menu() {
    Model model{};

    while (true) {
        printMenu();

        try {
            const auto choice =
                number("Choice: ", 9);

            switch (choice) {

                // 退出
                case 0:
                    return;

                // 人工输入
                case 1: {
                    const auto text =
                        ask("Text (one line): ");

                    const auto path =
                        ask("Output .huf: ");

                    if (
                        text.size() >
                        a5::maxRawBytes
                    ) {
                        throw std::length_error(
                            "Text too large"
                        );
                    }

                    a5::compressBytes(
                        a5::textToBytes(text),
                        path
                    );

                    std::cout << "Compressed\n";

                    break;
                }

                // 文件输入
                case 2: {
                    const auto source =
                        ask("Source path: ");

                    const auto path =
                        ask("Output .huf: ");

                    if (
                        a5::compress(source, path)
                    ) {
                        std::cout << "Compressed\n";
                    }

                    break;
                }

                // 随机输入
                case 3: {
                    const auto n = number(
                        "Length in bytes: ",
                        a5::maxRawBytes
                    );

                    const auto charset =
                        ask("Byte pool (ASCII recommended): ");

                    const auto path =
                        ask("Output .huf: ");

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

                    std::cout << "Compressed\n";

                    break;
                }

                // 解压
                case 4: {
                    const auto path =
                        ask("Archive path: ");

                    const auto output =
                        ask("Restored path: ");

                    if (
                        a5::decompress(path, output)
                    ) {
                        std::cout
                            << "Decompressed\n";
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
                            << "Byte absent\n";
                    }

                    break;
                }

                // 保存码表
                case 7: {
                    requireModel(model);

                    a5::saveCodeTable(
                        ask("Code table path: "),
                        model.freq,
                        model.codes
                    );

                    std::cout
                        << "Code table saved\n";

                    break;
                }

                // 更新频率模型
                case 8:
                    updateModel(model);
                    break;

                // 查询全部符号
                case 9: {
                    requireModel(model);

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
            std::cout << "End of input\n";

            return;

        } catch (const std::exception& e) {
            std::cout
                << "Error: "
                << e.what()
                << '\n';
        }
    }
}
