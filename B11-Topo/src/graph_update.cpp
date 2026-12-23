#include "graph_update.h"
#include <algorithm>
#include <queue>

namespace b11 {

int outDegree(const CSRGraph& g, int u) {
    return g.end(u) - g.begin(u);
}

std::vector<int> neighbors(const CSRGraph& g, int u) {
    std::vector<int> res;
    res.reserve(g.end(u) - g.begin(u));
    for (int p = g.begin(u); p < g.end(u); ++p)
        res.push_back(g.at(p));
    return res;
}

std::vector<int> inDegrees(const CSRGraph& g) {
    std::vector<int> indeg(g.n(), 0);
    for (int u = 0; u < g.n(); ++u)
        for (int p = g.begin(u); p < g.end(u); ++p)
            ++indeg[g.at(p)];
    return indeg;
}

bool isValidTopoOrder(const std::vector<int>& order, int n,
                      const std::vector<Edge>& edges) {
    if (static_cast<int>(order.size()) != n) return false;
    std::vector<int> pos(n, -1);
    for (int i = 0; i < n; ++i) pos[order[i]] = i;
    for (const auto& e : edges)
        if (pos[e.first] >= pos[e.second]) return false;  // u 必须排在 v 前
    return true;
}

bool topoLexMin(const CSRGraph& g, std::vector<int> indeg,
                std::vector<int>& order) {
    order.clear();
    std::priority_queue<int, std::vector<int>, std::greater<int>> pq;  // 小根堆
    for (int v = 0; v < g.n(); ++v)
        if (indeg[v] == 0) pq.push(v);
    while (!pq.empty()) {
        int u = pq.top(); pq.pop();
        order.push_back(u);
        for (int p = g.begin(u); p < g.end(u); ++p) {
            int v = g.at(p);
            if (--indeg[v] == 0) pq.push(v);
        }
    }
    return static_cast<int>(order.size()) == g.n();
}

// —— GraphUpdater ——
void GraphUpdater::rebuild() {
    g_.build(n_, edges_);
    indeg_ = b11::inDegrees(g_);   // 显式限定，避免被成员函数 inDegrees() 遮蔽
}

void GraphUpdater::init(int n, const std::vector<Edge>& edges) {
    n_ = n;
    edges_ = edges;
    rebuild();
}

int GraphUpdater::inDegree(int v) const {
    return (v >= 0 && v < n_) ? indeg_[v] : 0;
}

int GraphUpdater::outDegree(int u) const {
    return (u >= 0 && u < n_) ? b11::outDegree(g_, u) : 0;
}

std::vector<int> GraphUpdater::neighbors(int u) const {
    if (u < 0 || u >= n_) return {};
    return b11::neighbors(g_, u);
}

bool GraphUpdater::addEdge(int u, int v) {
    if (u < 0 || u >= n_ || v < 0 || v >= n_) return false;
    edges_.emplace_back(u, v);
    rebuild();
    return true;
}

bool GraphUpdater::removeEdge(int u, int v) {
    auto it = std::find(edges_.begin(), edges_.end(), Edge{u, v});
    if (it == edges_.end()) return false;
    edges_.erase(it);
    rebuild();
    return true;
}

bool GraphUpdater::topo(std::vector<int>& order) const {
    return topoSort(g_, indeg_, order);   // 复用丙的 topoSort，indeg 按值传副本
}

bool GraphUpdater::topoLexMin(std::vector<int>& order) const {
    return b11::topoLexMin(g_, indeg_, order);
}

} // namespace b11
