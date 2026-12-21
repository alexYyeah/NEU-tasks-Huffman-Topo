#pragma once

#include "csr_graph.h"
#include <istream>
#include <string>
#include <vector>

namespace b11 {

// 资源上限
inline constexpr int maxVertices = 1'000'000;
inline constexpr int maxEdges = 5'000'000;

struct GraphInput {
    int n{};
    std::vector<Edge> edges;
    std::vector<int> indeg;
};

// 读取一张图，保留后续输入
GraphInput readGraph(std::istream& input);

// 从文件读取一张图
GraphInput readGraphFile(const std::string& path);

}
