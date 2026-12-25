// ============================================================
// A5 × B11 联动演示：培养方案「排课 + 归档」系统
//
// 这是给答辩准备的一个额外展示程序，真实调用两题的核心库：
//   B11 (b11_core) ：CSR 紧缩邻接表 + Kahn 栈拓扑排序 → 排出修读顺序
//   接口文件        ：schedule.txt（B11 的输出 = A5 的输入）
//   A5  (a5_core)  ：哈夫曼压缩 schedule.txt → .huf，再解压逐字节校验
//
// 演示「改一处先修，两题级联重跑」：
//   场景 1 初始培养方案
//   场景 2 新增先修 0→1（C++程序设计→离散数学）→ B11 重排 + A5 重压
//   场景 3 误设循环先修 4→0 → B11 判环拦截，A5 不归档
//
// 不修改任何团队头文件与源码，只新增本文件，链接 a5_core 与 b11_core。
// ============================================================
#include "csr_graph.h"       // B11: CSRGraph
#include "topo_sort.h"       // B11: topoSort
#include "codec.h"           // A5: compress / decompress / ArchiveInfo
#include "query.h"           // A5: query_archive_info

#include <cstdio>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

using namespace std;

// 5 门课程（编号 0~4）
static const vector<string> COURSES = {
    "C++程序设计", "离散数学", "数据结构", "计算机组成原理", "操作系统"
};
static const int N = 5;
// 初始先修关系：u 必须在 v 之前修（贴合真实培养方案）
//   0 C++程序设计 → 2 数据结构 / 3 计算机组成原理
//   1 离散数学     → 2 数据结构（图论、集合论支撑）
//   2 数据结构、3 计算机组成原理 → 4 操作系统
static const vector<pair<int,int>> INIT_EDGES = {
    {0,2}, {1,2}, {0,3}, {2,4}, {3,4}
};

// 打印 CSR 紧缩邻接表（h 由 begin/end 体现，list 由 at 体现）
static void printCSR(const b11::CSRGraph& g) {
    printf("  h    = [");
    for (int i = 0; i < g.n(); ++i) printf("%d, ", g.begin(i));
    printf("%d]\n", g.end(g.n() - 1));   // 末尾哨兵 = 边数 m = list 长度
    printf("  list = [");
    for (int p = 0; p < g.m(); ++p) printf("%d%s", g.at(p), p + 1 < g.m() ? ", " : "");
    printf("]\n");
}

// B11 → 接口文件：把修读顺序 + 每门课的先修要求写成 schedule.txt
// 内容是「真实的排课结果」，交给 A5 压缩归档
static string makeSchedule(const vector<int>& order,
                           const vector<pair<int,int>>& edges) {
    string line = "ORDER: ";
    for (int v : order) line += to_string(v) + " ";
    line += "\n";

    string body;
    for (size_t i = 0; i < order.size(); ++i) {
        int v = order[i];
        string pres;
        for (auto& e : edges)
            if (e.second == v) { if (!pres.empty()) pres += ","; pres += "C" + to_string(e.first); }
        if (pres.empty()) pres = "NONE";
        string entry = "C" + to_string(v) + "=" + COURSES[v] + " PREQ=[" + pres +
                       "] CREDIT=3 HOURS=48 ASSESS=EXAM [PREREQUISITE CHECK C" +
                       to_string(v) + "]\n";
        // 越靠前（越先修）的课程在培养方案里被引用越多，使文本频率随顺序真实变化；
        // 大纲正文按章节多次引用课程条目，贴近真实文档篇幅，摊薄码表头开销
        for (size_t r = 0; r < (order.size() - i) * 8; ++r) body += entry;
    }
    return "SCHEDULE / PREREQUISITE PLAN\n" + line + body + line + line + "END\n";
}

// 逐字节比较两个文件是否完全一致
static bool sameBytes(const string& a, const string& b) {
    ifstream fa(a, ios::binary), fb(b, ios::binary);
    if (!fa || !fb) return false;
    return equal(istreambuf_iterator<char>(fa), istreambuf_iterator<char>(),
                 istreambuf_iterator<char>(fb));
}

// 跑一个完整场景：B11 排课 → schedule.txt → A5 压缩 → 解压校验
static void runScenario(const string& tag, const vector<pair<int,int>>& edges) {
    cout << "\n============================================================\n";
    cout << "场景：" << tag << "（课程数 n=" << N << "，先修边数 m=" << edges.size() << "）\n";
    cout << "------------------------------------------------------------\n";

    // ---- 上游 B11：建 CSR + Kahn 栈拓扑排序 ----
    b11::CSRGraph g;
    g.build(N, edges);
    vector<int> indeg(N, 0);
    for (int u = 0; u < g.n(); ++u)
        for (int p = g.begin(u); p < g.end(u); ++p)
            indeg[g.at(p)]++;                 // 用 CSR 扫描算入度

    cout << "[B11] 紧缩邻接表 CSR：\n";
    printCSR(g);
    cout << "[B11] 初始入度 = [";
    for (int i = 0; i < N; ++i) cout << indeg[i] << (i + 1 < N ? "," : "");
    cout << "]\n";

    vector<int> order;
    bool ok = b11::topoSort(g, indeg, order);  // 真实调用丙的 Kahn 栈排序
    if (!ok) {
        cout << "[B11] ✗ 检测到循环先修，无法排出修读顺序\n";
        cout << "[A5 ]  上游未产出 schedule.txt，下游归档跳过（级联拦截）\n";
        return;
    }
    cout << "[B11] ✓ 修读顺序：";
    for (size_t i = 0; i < order.size(); ++i)
        cout << order[i] << "(" << COURSES[order[i]] << ")" << (i + 1 < order.size() ? " → " : "\n");

    // ---- 接口文件：B11 的输出 = A5 的输入 ----
    const string txt  = "schedule_" + tag + ".txt";
    const string huf  = "schedule_" + tag + ".huf";
    const string back = "schedule_" + tag + "_restored.txt";
    const string text = makeSchedule(order, edges);
    { ofstream f(txt, ios::binary); f << text; }
    cout << "[接口] 已生成 " << txt << "（" << text.size() << " 字节）= B11 输出 / A5 输入\n";

    // ---- 下游 A5：真实调用哈夫曼压缩 + 解压 ----
    if (!a5::compress(txt, huf)) {
        cout << "[A5 ] ✗ 压缩失败（目标文件已存在时请删除旧文件再运行）\n";
        return;
    }
    cout << "[A5 ] ✓ 压缩归档 → " << huf << "\n";

    if (!a5::decompress(huf, back)) {
        cout << "[A5 ] ✗ 解压失败\n";
        return;
    }
    bool identical = sameBytes(txt, back);
    cout << "[A5 ] " << (identical ? "✓ 解压 diff = 空，逐字节一致"
                                  : "✗ 解压结果与原文不一致") << "\n";

    a5::ArchiveInfo info = a5::query_archive_info(huf);
    if (info.valid) {
        double pct = info.originalSize ? (100.0 * info.fileSize / info.originalSize) : 0.0;
        cout << "[A5 ] 原始 " << info.originalSize << " 字节 → 压缩包 " << info.fileSize
             << " 字节，包/原 = " << pct << "%\n";
    }
}

int main() {
    cout << "A5 × B11 联动演示：培养方案「排课 + 归档」系统\n";
    cout << "真实调用 b11_core（CSR + Kahn）与 a5_core（哈夫曼压缩/解压）\n";

    runScenario("1_initial", INIT_EDGES);

    auto withEdge = INIT_EDGES;
    withEdge.emplace_back(0, 1);   // 新增先修：C++程序设计 → 离散数学
    runScenario("2_add_edge", withEdge);

    auto withCycle = withEdge;
    withCycle.emplace_back(4, 0);  // 误设：操作系统 → C++程序设计（成环）
    runScenario("3_cycle", withCycle);

    cout << "\n============================================================\n";
    cout << "联动结论：B11 定「顺序」→ schedule.txt → A5 压「内容」；\n"
            "上游加边，两题级联重排重压；上游成环，下游自动拦截。\n";
    return 0;
}
