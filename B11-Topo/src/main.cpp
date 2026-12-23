#include "csr_graph.h"
#include "graph_input.h"
#include "topo_sort.h"
#include "cycle_detection.h"
#include <algorithm>
#include <cstdio>
#include <iostream>
#include <numeric>
#include <random>
#include <sstream>
#include <string>
#include <vector>

using namespace std;
using namespace b11;

namespace b11 {
int outDegree(const CSRGraph& g, int u);
vector<int> neighbors(const CSRGraph& g, int u);
vector<int> inDegrees(const CSRGraph& g);
bool isValidTopoOrder(const vector<int>& order, int n, const vector<Edge>& edges);
bool topoLexMin(const CSRGraph& g, vector<int> indeg, vector<int>& order);
class GraphUpdater {
public:
    void init(int n, const vector<Edge>& edges = {});
    int n() const { return n_; }
    int m() const { return static_cast<int>(edges_.size()); }
    int inDegree(int v) const;
    int outDegree(int u) const;
    vector<int> neighbors(int u) const;
    const vector<int>& inDegrees() const { return indeg_; }
    bool addEdge(int u, int v);
    bool removeEdge(int u, int v);
    void rebuild();
    bool topo(vector<int>& order) const;
    bool topoLexMin(vector<int>& order) const;
    const CSRGraph& csr() const { return g_; }
    const vector<Edge>& edges() const { return edges_; }
private:
    int n_{};
    vector<Edge> edges_;
    vector<int> indeg_;
    CSRGraph g_;
};
}

static void printVec(const vector<int>& v) {
    for (int x : v) cout << x << " ";
    cout << "\n";
}

// 分层输出拓扑序：入度为 0 的在第 0 层，逐层剥掉
// 层数 = 顶点 u 的"最长前驱链长度"
static vector<vector<int>> topoLayers(const CSRGraph& g, const vector<int>& indeg) {
    vector<int> deg = indeg, layer(g.n(), -1);
    vector<int> cur;
    for (int v = 0; v < g.n(); ++v)
        if (deg[v] == 0) { cur.push_back(v); layer[v] = 0; }
    int lv = 0;
    while (!cur.empty()) {
        vector<int> nxt;
        for (int u : cur)
            for (int p = g.begin(u); p < g.end(u); ++p)
                if (--deg[g.at(p)] == 0) {
                    int v = g.at(p);
                    layer[v] = lv + 1;
                    nxt.push_back(v);
                }
        cur = nxt; ++lv;
    }
    vector<vector<int>> res(lv);
    for (int v = 0; v < g.n(); ++v)
        if (layer[v] >= 0) res[layer[v]].push_back(v);
    return res;
}

// 按 CSR 结构打印邻接关系，验收时演示"紧缩存储长什么样"
static void printCSR(const CSRGraph& g) {
    printf("  h    = [");
    for (int i = 0; i < g.n(); ++i) printf("%d, ", g.begin(i));
    printf("%d]\n", g.n() > 0 ? g.end(g.n() - 1) : 0);
    for (int u = 0; u < g.n(); ++u) {
        printf("  %d ->", u);
        for (int p = g.begin(u); p < g.end(u); ++p) printf(" %d", g.at(p));
        printf("   (出度 %d)\n", g.end(u) - g.begin(u));
    }
}

// 可选：导出 Graphviz DOT 文件
static bool exportDOT(const CSRGraph& g, const char* filename) {
    FILE* fp = fopen(filename, "w");
    if (!fp) return false;
    fprintf(fp, "digraph G {\n  rankdir=LR;\n");
    for (int u = 0; u < g.n(); ++u)
        for (int p = g.begin(u); p < g.end(u); ++p)
            fprintf(fp, "  %d -> %d;\n", u, g.at(p));
    fprintf(fp, "}\n");
    fclose(fp);
    return true;
}

// 随机生成：先排列顶点，只连"排列中前->后"的边 => 天然 DAG（无环）
static vector<Edge> genRandomDAG(int n, int m, unsigned seed) {
    mt19937 rng(seed);
    vector<int> perm(n);
    iota(perm.begin(), perm.end(), 0);
    shuffle(perm.begin(), perm.end(), rng);
    vector<Edge> edges;
    uniform_int_distribution<int> dist(0, n - 1);
    while ((int)edges.size() < m && n >= 2) {
        int a = dist(rng), b = dist(rng);
        if (a == b) continue;
        int u = min(perm[a], perm[b]), v = max(perm[a], perm[b]);
        edges.emplace_back(u, v);
    }
    return edges;
}

static void showMenu() {
    cout << "\n========== B11 紧缩邻接表与拓扑排序 ==========\n"
         << " 1 人工输入图          2 文件读图          3 随机生成 DAG\n"
         << " 4 打印 CSR 结构       5 Kahn 拓扑排序     6 环检测\n"
         << " 7 分层输出 / 导出DOT  8 查询与更新        9 字典序最小拓扑序\n"
         << " 0 退出\n> ";
}

void run_menu() {
    GraphUpdater gu;
    bool loaded = false;
    while (true) {
        showMenu();
        int op;
        if (!(cin >> op)) break;
        try {
            switch (op) {
            case 1: {  // 人工输入：n m 后跟 m 行 "u v"
                int n, m;
                cout << "输入 n m: "; cin >> n >> m;
                vector<Edge> es;
                cout << "输入 " << m << " 条边 (u v):\n";
                for (int i = 0; i < m; ++i) { int u, v; cin >> u >> v; es.emplace_back(u, v); }
                gu.init(n, es); loaded = true;
                cout << "已读入 n=" << n << " m=" << m << "\n";
                break;
            }
            case 2: {  // 文件读图
                string path;
                cout << "文件路径: "; cin >> path;
                GraphInput gi = readGraphFile(path);
                gu.init(gi.n, gi.edges); loaded = true;
                cout << "已读入 n=" << gi.n << " m=" << gi.edges.size() << "\n";
                break;
            }
            case 3: {  // 随机 DAG
                int n, m;
                cout << "输入 n m: "; cin >> n >> m;
                auto es = genRandomDAG(n, m, 2026);
                gu.init(n, es); loaded = true;
                cout << "已生成随机 DAG n=" << n << " m=" << es.size() << "\n";
                break;
            }
            case 4:
                if (!loaded) { cout << "请先载入图\n"; break; }
                printCSR(gu.csr());
                break;
            case 5: {  // Kahn + 栈，合法性检查
                if (!loaded) { cout << "请先载入图\n"; break; }
                vector<int> order;
                bool ok = gu.topo(order);
                if (!ok) cout << "图中有环，无法拓扑排序\n";
                else cout << "拓扑序列：" << (printVec(order), "")
                          << " 合法性 " << (isValidTopoOrder(order, gu.n(), gu.edges()) ? "通过" : "失败") << "\n";
                break;
            }
            case 6: {  // 环检测（hasCycle 基于 topoSort，安全）
                if (!loaded) { cout << "请先载入图\n"; break; }
                auto indeg = inDegrees(gu.csr());
                cout << (hasCycle(gu.csr(), indeg) ? "检测到环\n" : "无环（DAG）\n");
                break;
            }
            case 7: {  // 分层输出 / DOT 导出
                if (!loaded) { cout << "请先载入图\n"; break; }
                auto indeg = inDegrees(gu.csr());
                if (hasCycle(gu.csr(), indeg)) { cout << "图中有环，无法分层\n"; break; }
                auto layers = topoLayers(gu.csr(), indeg);
                for (size_t i = 0; i < layers.size(); ++i) {
                    cout << "第 " << i << " 层："; printVec(layers[i]);
                }
                cout << "导出 DOT 文件名(空跳过): ";
                string fn; cin >> fn;
                if (!fn.empty()) cout << (exportDOT(gu.csr(), fn.c_str()) ? "导出成功\n" : "导出失败\n");
                break;
            }
            case 8: {  // 查询与更新（甲主责）
                if (!loaded) { cout << "请先载入图\n"; break; }
                int u;
                cout << "查询顶点 u: "; cin >> u;
                cout << "  入度=" << gu.inDegree(u) << " 出度=" << gu.outDegree(u) << " 邻接=";
                printVec(gu.neighbors(u));
                char act;
                cout << "是否加/删边？(a=加边 d=删边 n=跳过): "; cin >> act;
                if (act == 'a' || act == 'd') {
                    int x, y;
                    cout << "输入边 u v: "; cin >> x >> y;
                    bool ok = (act == 'a') ? gu.addEdge(x, y) : gu.removeEdge(x, y);
                    if (ok) {
                        cout << "已更新并重建 CSR，重排：";
                        vector<int> order;
                        if (gu.topo(order)) printVec(order);
                        else cout << "检测到环\n";
                    } else cout << "边不存在或越界\n";
                }
                break;
            }
            case 9: {  // 字典序最小拓扑序（P1 扩展）
                if (!loaded) { cout << "请先载入图\n"; break; }
                vector<int> order;
                bool ok = gu.topoLexMin(order);
                if (!ok) cout << "图中有环，无法拓扑排序\n";
                else { cout << "字典序最小拓扑序："; printVec(order); }
                break;
            }
            case 0:
                cout << "再见\n";
                return;
            default:
                cout << "无效选项\n";
            }
        } catch (const std::exception& e) {
            cout << "错误：" << e.what() << "\n";
        }
    }
}

int main() {
    run_menu();
    return 0;
}
