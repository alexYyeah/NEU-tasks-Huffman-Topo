#include "graph_input.h"
#include <charconv>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <system_error>

namespace {

// 读取一个完整的十进制整数 token（不接受 + 号）
int readInt(std::istream& input, const char* field) {
    std::string token;

    if (!(input >> token)) {
        if (input.bad()) {
            throw std::runtime_error("输入流读取失败");
        }

        throw std::invalid_argument(
            std::string("缺少或无法读取整数: ") + field
        );
    }

    int value{};
    const char* first = token.data();
    const char* last = first + token.size();

    const auto result = std::from_chars(
        first, last, value
    );

    if (
        result.ec != std::errc{} ||
        result.ptr != last
    ) {
        throw std::invalid_argument(
            std::string("非法整数: ") + field
        );
    }

    return value;
}

}

namespace b11 {

GraphInput readGraph(std::istream& input) {
    // 1. 读取顶点数量和边数量
    const int n = readInt(input, "n");
    const int m = readInt(input, "m");

    // 2. 检查数量及资源上限
    if (n < 0 || m < 0 || (n == 0 && m != 0)) {
        throw std::invalid_argument("非法顶点数或边数");
    }

    if (n > maxVertices || m > maxEdges) {
        throw std::length_error("图超过资源上限");
    }

    // 3. 创建输入结果
    GraphInput graph;
    graph.n = n;

    graph.edges.reserve(
        static_cast<std::size_t>(m)
    );

    graph.indeg.resize(
        static_cast<std::size_t>(n), 0
    );

    // 4. 按声明边数读取、校验、保存
    for (int i = 0; i < m; ++i) {
        const int u = readInt(input, "u");
        const int v = readInt(input, "v");

        if (
            u < 0 || u >= n ||
            v < 0 || v >= n
        ) {
            throw std::out_of_range("边的顶点编号越界");
        }

        graph.edges.emplace_back(u, v);

        ++graph.indeg[v];
    }

    // 5. 全部成功后返回
    return graph;
}

GraphInput readGraphFile(const std::string& path) {
    if (path.empty() ||
        path.find('\0') != std::string::npos) {

        throw std::invalid_argument(
            "文件路径为空或含空字符"
        );
    }

    std::ifstream file(std::filesystem::u8path(path));

    if (!file) {
        throw std::runtime_error(
            "无法打开图文件: " + path
        );
    }

    GraphInput graph = readGraph(file);

    // 一个文件只允许一张图
    // 尾随空白不算额外数据
    std::string extra;

    if (file >> extra) {
        throw std::invalid_argument(
            "边数量之后存在额外数据"
        );
    }

    if (file.bad() || !file.eof()) {
        throw std::runtime_error(
            "检查文件末尾失败"
        );
    }

    return graph;
}

}
