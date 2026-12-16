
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
