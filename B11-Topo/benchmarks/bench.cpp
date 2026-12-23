#include "csr_graph.h"
#include <algorithm>
#include <cassert>
#include <chrono>
#include <iostream>
#include <numeric>
#include <random>
#include <stack>
#include <string>
#include <utility>
#include <vector>

namespace b11 {
using Clock = std::chrono::steady_clock;
static double durMs(Clock::time_point a, Clock::time_point b) {
    return std::chrono::duration<double, std::milli>(b - a).count();
}

static std::vector<Edge> genRandomDAG(int n, int m, unsigned seed) {
    std::mt19937 rng(seed);
    std::vector<int> perm(n);
    std::iota(perm.begin(), perm.end(), 0);
    std::shuffle(perm.begin(), perm.end(), rng);
    std::vector<Edge> edges;
    std::uniform_int_distribution<int> dist(0, n - 1);
    while (static_cast<int>(edges.size()) < m && n >= 2) {
        int a = dist(rng), b = dist(rng);
        if (a == b) continue;
        int u = std::min(perm[a], perm[b]), v = std::max(perm[a], perm[b]);
        edges.emplace_back(u, v);
    }
    return edges;
}

struct BenchRow {
    std::string store;
    double buildMs, topoMs;
    size_t memBytes;
};

// CSR：建图用团队 CSRGraph::build，遍历只用 begin/end/at
static BenchRow benchCSR(int n, const std::vector<Edge>& edges) {
    auto t0 = Clock::now();
    CSRGraph g; g.build(n, edges);
    auto t1 = Clock::now();
    std::vector<int> indeg(n, 0);
    for (int u = 0; u < n; ++u)
        for (int p = g.begin(u); p < g.end(u); ++p) ++indeg[g.at(p)];
    std::stack<int> st;
    for (int v = 0; v < n; ++v) if (indeg[v] == 0) st.push(v);
    std::vector<int> order; order.reserve(n);
    while (!st.empty()) {
        int u = st.top(); st.pop(); order.push_back(u);
        for (int p = g.begin(u); p < g.end(u); ++p)
            if (--indeg[g.at(p)] == 0) st.push(g.at(p));
    }
    auto t2 = Clock::now();
    assert(static_cast<int>(order.size()) == n);
    size_t mem = (size_t)(n + 1 + (int)edges.size()) * sizeof(int);
    return {"CSR", durMs(t0, t1), durMs(t1, t2), mem};
}

static BenchRow benchAdjList(int n, const std::vector<Edge>& edges) {
    auto t0 = Clock::now();
    std::vector<std::vector<int>> adj(n);
    for (const auto& e : edges) adj[e.first].push_back(e.second);
    auto t1 = Clock::now();
    std::vector<int> indeg(n, 0);
    for (const auto& e : edges) ++indeg[e.second];
    std::stack<int> st;
    for (int v = 0; v < n; ++v) if (indeg[v] == 0) st.push(v);
    std::vector<int> order; order.reserve(n);
    while (!st.empty()) {
        int u = st.top(); st.pop(); order.push_back(u);
        for (int v : adj[u]) if (--indeg[v] == 0) st.push(v);
    }
    auto t2 = Clock::now();
    size_t mem = (size_t)n * sizeof(std::vector<int>) + (size_t)edges.size() * sizeof(int);
    return {"邻接表", durMs(t0, t1), durMs(t1, t2), mem};
}

static BenchRow benchMatrix(int n, const std::vector<Edge>& edges) {
    auto t0 = Clock::now();
    std::vector<std::vector<unsigned char>> mat(n, std::vector<unsigned char>(n, 0));
    std::vector<int> indeg(n, 0);
    for (const auto& e : edges) { mat[e.first][e.second] = 1; ++indeg[e.second]; }
    auto t1 = Clock::now();
    std::stack<int> st;
    for (int v = 0; v < n; ++v) if (indeg[v] == 0) st.push(v);
    std::vector<int> order; order.reserve(n);
    while (!st.empty()) {
        int u = st.top(); st.pop(); order.push_back(u);
        for (int v = 0; v < n; ++v)
            if (mat[u][v] && --indeg[v] == 0) st.push(v);
    }
    auto t2 = Clock::now();
    size_t mem = (size_t)n * n * sizeof(unsigned char);
    return {"邻接矩阵", durMs(t0, t1), durMs(t1, t2), mem};
}

} // namespace b11

int main() {
    using namespace b11;
    std::cout << "=== 性能对比 bench（固定种子 2026，-O2，可复现）===\n";
    std::vector<std::pair<int,int>> scales = {{300, 1000}, {800, 4000}};
    for (const auto& s : scales) {
        int n = s.first, m = s.second;
        auto edges = genRandomDAG(n, m, 2026);
        std::cout << "\n规模 n=" << n << ", m=" << edges.size() << "\n";
        std::cout << "存储\t\t建图(ms)\t排序(ms)\t内存(KB)\n";
        std::vector<BenchRow> rows = {
            benchCSR(n, edges), benchAdjList(n, edges), benchMatrix(n, edges)
        };
        for (const auto& r : rows)
            std::cout << r.store << "\t\t" << r.buildMs << "\t\t"
                      << r.topoMs << "\t\t" << r.memBytes / 1024.0 << "\n";
    }
    return 0;
}
