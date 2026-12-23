#include "graph_update.h"
#include "csr_graph.h"
#include "topo_sort.h"
#include <algorithm>
#include <queue>

namespace b11 {

// 团队 graph_update.h 待评审（空 TODO），此处给出与 main.cpp 一致的类定义
class GraphUpdater {
public:
    void init(int n, const std::vector<Edge>& edges = {});
    int n() const { return n_; }
    int m() const { return static_cast<int>(edges_.size()); }
    int inDegree(int v) const;
    int outDegree(int u) const;
    std::vector<int> neighbors(int u) const;
    const std::vector<int>& inDegrees() const { return indeg_; }
    bool addEdge(int u, int v);
    bool removeEdge(int u, int v);
    void rebuild();
    bool topo(std::vector<int>& order) const;
    bool topoLexMin(std::vector<int>& order) const;
    const CSRGraph& csr() const { return g_; }
    const std::vector<Edge>& edges() const { return edges_; }
private:
    int n_{};
    std::vector<Edge> edges_;
    std::vector<int> indeg_;
    CSRGraph g_;
};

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
        if (pos[e.first] >= pos[e.second]) return false;
    return true;
}

bool topoLexMin(const CSRGraph& g, std::vector<int> indeg,
                std::vector<int>& order) {
    order.clear();
    std::priority_queue<int, std::vector<int>, std::greater<int>> pq;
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

void GraphUpdater::rebuild() {
    g_.build(n_, edges_);
    indeg_ = b11::inDegrees(g_);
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
    return topoSort(g_, indeg_, order);
}

bool GraphUpdater::topoLexMin(std::vector<int>& order) const {
    return b11::topoLexMin(g_, indeg_, order);
}

} // namespace b11
