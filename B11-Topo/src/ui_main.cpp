#include <iostream>
#include <cstdio>
#include <string>
#include <vector>
#include "csr_graph.h"
using namespace std;
using namespace b11;

void run_menu() {
    std::cout << "B11 project scaffold: algorithms pending.\n";
    // TODO: 实现控制台菜单。
    
// 分层输出拓扑序：入度为 0 的在第 0 层，逐层剥掉
// 层数 = 顶点 u 的"最长前驱链长度"，能直观看出任务先后关系
vector<vector<int>> topoLayers(const CSRGraph& g,
                                         const vector<int>& indeg) {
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
    for (int v = 0; v < g.n(); ++v) res[layer[v]].push_back(v);
    return res;   // 有环时部分顶点 layer 为 -1，调用前先确认是 DAG
}

// 按 CSR 结构打印邻接关系，验收时演示"紧缩存储长什么样"
void printCSR(const CSRGraph& g) {
    // 先打印 h 数组：h[i] 是顶点 i 的邻接表在 list 中的起始下标
    printf("  h    = [");
    for (int i = 0; i < g.n(); ++i)
        printf("%d, ", g.begin(i));
    printf("%d]\n", g.end(g.n() - 1));   // 最后多一个哨兵，等于 list 的总长度 m

    // 再逐个顶点打印邻接表
    for (int u = 0; u < g.n(); ++u) {
        printf("  %d ->", u);
        for (int p = g.begin(u); p < g.end(u); ++p)
            printf(" %d", g.at(p));
        printf("   (出度 %d)\n", g.end(u) - g.begin(u));
    }
}
}

// 可选：导出 Graphviz DOT 文件，用 Graphviz 渲染成图
bool exportDOT(const CSRGraph& g, const char* filename) {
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
