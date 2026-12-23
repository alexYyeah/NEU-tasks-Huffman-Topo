// TODO: topo 功能测试；实现后注册到 CTest。
#include "csr_graph.h"
#include "topo_sort.h"   // TODO: 按你们项目里拓扑排序实际所在的头文件名修改

#include <cstdio>
#include <utility>
#include <vector>

using namespace std;
using namespace b11;     // CSRGraph 在 b11 里；若 topoSort/dfsSort 也在 b11，此行同时覆盖

// ============================================================
// 辅助函数
// ============================================================

// 从边表建图。示例：makeGraph(3, {{0,1},{1,2}})
CSRGraph makeGraph(int n, const vector<pair<int, int>>& edges) {
    CSRGraph g;
    vector<Edge> es;
    es.reserve(edges.size());
    for (const auto& e : edges) es.push_back(Edge{e.first, e.second});
    g.build(n, es);
    return g;
}

// 从边表算入度（topoSort 需要 indeg 参数，且必须算对，否则结果无意义）
vector<int> calcIndeg(const CSRGraph& g) {
    vector<int> d(g.n(), 0);
    for (int u = 0; u < g.n(); ++u)
        for (int p = g.begin(u); p < g.end(u); ++p)
            ++d[g.at(p)];
    return d;
}

// 拓扑序合法性校验器（测试的核心！）：
// 长度必须等于 n、每个点恰好出现一次、且每条边 u→v 都满足 u 排在 v 前面。
// 注意：拓扑序不唯一，所以测 DAG 时只验合法性，绝不比对具体序列。
bool validTopo(const CSRGraph& g, const vector<int>& order) {
    const int n = g.n();
    if (static_cast<int>(order.size()) != n) return false;
    vector<int> pos(n, -1);
    for (int i = 0; i < n; ++i) {
        const int u = order[i];
        if (u < 0 || u >= n || pos[u] != -1) return false;  // 越界或重复
        pos[u] = i;
    }
    for (int u = 0; u < n; ++u)
        for (int p = g.begin(u); p < g.end(u); ++p)
            if (pos[u] >= pos[g.at(p)]) return false;       // 边 u→v 却 u 在 v 后面
    return true;
}

bool hasEdge(const CSRGraph& g, int u, int v) {
    for (int p = g.begin(u); p < g.end(u); ++p)
        if (g.at(p) == v) return true;
    return false;
}

// 环路径合法性校验：相邻点之间必须有边，且末尾要连回开头（闭环）
bool validCycle(const CSRGraph& g, const vector<int>& cyc) {
    if (cyc.empty()) return false;
    for (size_t i = 0; i + 1 < cyc.size(); ++i)
        if (!hasEdge(g, cyc[i], cyc[i + 1])) return false;
    return hasEdge(g, cyc.back(), cyc.front());
}

// ============================================================
// 测试用例
// ============================================================

// 用例 1：空图 n=0
bool test_empty() {
    CSRGraph g = makeGraph(0, {});
    vector<int> order, cycle;
    if (!dfsSort(g, order, cycle)) return false;
    if (!order.empty() || !cycle.empty()) return false;
    if (!topoSort(g, calcIndeg(g), order)) return false;
    return order.empty();
}

// 用例 2：单点无边
bool test_single() {
    CSRGraph g = makeGraph(1, {});
    vector<int> order, cycle;
    if (!dfsSort(g, order, cycle)) return false;
    if (order != vector<int>{0}) return false;
    if (!topoSort(g, calcIndeg(g), order)) return false;
    return order == vector<int>{0};
}

// 用例 3：链 0→1→2，拓扑序唯一，可以精确断言
bool test_chain() {
    CSRGraph g = makeGraph(3, {{0, 1}, {1, 2}});
    vector<int> order, cycle;
    if (!dfsSort(g, order, cycle)) return false;
    if (order != vector<int>{0, 1, 2}) return false;
    if (!topoSort(g, calcIndeg(g), order)) return false;
    return order == vector<int>{0, 1, 2};
}

// 用例 4：菱形 DAG（0→1,0→2,1→3,2→3）——拓扑序不唯一，只验合法性
bool test_diamond() {
    CSRGraph g = makeGraph(4, {{0, 1}, {0, 2}, {1, 3}, {2, 3}});
    vector<int> order1, order2, cycle;
    if (!dfsSort(g, order1, cycle)) return false;
    if (!validTopo(g, order1)) return false;
    if (!cycle.empty()) return false;                 // 成功时不应残留环
    if (!topoSort(g, calcIndeg(g), order2)) return false;
    return validTopo(g, order2);
}

// 用例 5：不连通图（0→1 与 2→3 两个独立部分，外加孤立点 4）
bool test_disconnected() {
    CSRGraph g = makeGraph(5, {{0, 1}, {2, 3}});
    vector<int> order, cycle;
    if (!dfsSort(g, order, cycle)) return false;
    if (!validTopo(g, order)) return false;
    if (!topoSort(g, calcIndeg(g), order)) return false;
    return validTopo(g, order);
}

// 用例 6：环 0→1→2→0 —— 两个实现都必须报失败，且 dfsSort 给出合法环路径
bool test_cycle() {
    CSRGraph g = makeGraph(3, {{0, 1}, {1, 2}, {2, 0}});
    vector<int> order, cycle;
    if (dfsSort(g, order, cycle)) return false;       // 必须返回 false
    if (!validCycle(g, cycle)) return false;          // 环路径必须真实存在且闭环
    if (topoSort(g, calcIndeg(g), order)) return false;
    return true;
}

// 用例 7：自环 0→0 —— 环就是 [0]
bool test_self_loop() {
    CSRGraph g = makeGraph(1, {{0, 0}});
    vector<int> order, cycle;
    if (dfsSort(g, order, cycle)) return false;
    if (cycle != vector<int>{0}) return false;
    if (topoSort(g, calcIndeg(g), order)) return false;
    return true;
}

// 用例 8：稍大的 DAG 两实现互检（0→2, 1→2, 2→3, 3→4, 1→5, 5→4）
bool test_cross_check() {
    CSRGraph g = makeGraph(6, {{0, 2}, {1, 2}, {2, 3}, {3, 4}, {1, 5}, {5, 4}});
    vector<int> order1, order2, cycle;
    if (!dfsSort(g, order1, cycle)) return false;
    if (!validTopo(g, order1)) return false;
    if (!topoSort(g, calcIndeg(g), order2)) return false;
    if (!validTopo(g, order2)) return false;
    // 两个都是合法拓扑序即可，不强求相等
    return true;
}
