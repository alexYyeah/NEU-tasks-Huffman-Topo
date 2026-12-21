
#include "csr_graph.h"
#include <stdexcept>
#include <cstddef>
#include <limits>

namespace b11 {

void CSRGraph::build(
    int n,
    const std::vector<Edge>& edges
) {
    if (n < 0) {
        throw std::invalid_argument("negative vertex count");
    }
    if (edges.size() > static_cast<std::size_t>(
                           std::numeric_limits<int>::max())) {
        throw std::length_error("edge count exceeds int range");
    }

    // 1. 统计出度，将计数向右移动一个位置。
    std::vector<int> h(static_cast<std::size_t>(n) + 1, 0);

    for (const Edge& edge : edges) {
        const int u = edge.first;
        const int v = edge.second;

        if (u < 0 || u >= n || v < 0 || v >= n) {
            throw std::out_of_range("edge endpoint out of range");
        }

        ++h[static_cast<std::size_t>(u) + 1];
    }

    // 2. 计算前缀和，确定各个顶点的起始位置。
    for (std::size_t i = 1; i < h.size(); ++i) {
        h[i] += h[i - 1];
    }

    // 3. 将边的终点写入所属的连续区间。
    std::vector<int> list(edges.size());
    std::vector<int> cursor = h;

    for (const Edge& edge : edges) {
        const int u = edge.first;
        const int v = edge.second;

        const int p = cursor[u]++;
        list[p] = v;
    }

    // 4. 构建成功后，再更新对象中的成员。
    h_.swap(h);
    list_.swap(list);
    n_ = n;
}

int CSRGraph::n() const {
    return n_;
}

int CSRGraph::m() const {
    return static_cast<int>(list_.size());
}

int CSRGraph::begin(int u) const {
    if (u < 0 || u >= n_) {
        throw std::out_of_range("vertex out of range");
    }
    return h_.at(static_cast<std::size_t>(u));
}

int CSRGraph::end(int u) const {
    if (u < 0 || u >= n_) {
        throw std::out_of_range("vertex out of range");
    }
    return h_.at(static_cast<std::size_t>(u) + 1);
}

int CSRGraph::at(int p) const {
    if (p < 0 || p >= m()) {
        throw std::out_of_range("edge index out of range");
    }
    return list_.at(static_cast<std::size_t>(p));
}

}
