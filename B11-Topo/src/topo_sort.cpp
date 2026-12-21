#include "topo_sort.h"
#include <stdexcept>
#include <stack>
#include <vector>
#include <algorithm>
using namespace std;
using namespace b11;

namespace b11 {

bool topoSort(const CSRGraph& g, const vector<int>& indeg,
              vector<int>& order) {
    vector<int> deg = indeg;     
    stack<int> st;                
    order.clear();

    for (int v = 0; v < g.n(); ++v)
        if (deg[v] == 0) st.push(v);  

    while (!st.empty()) {
        int u = st.top(); st.pop();
        order.push_back(u);          
        for (int p = g.begin(u); p < g.end(u); ++p) { 
            int v = g.at(p);
            if (--deg[v] == 0) st.push(v);            
        }
    }
    return static_cast<int>(order.size()) == g.n();  } 

  bool dfs(int u, const CSRGraph& g, vector<int>& color,
         vector<int>& post, vector<int>& cycle) {
    color[u] = 1;
    for (int p = g.begin(u); p < g.end(u); ++p) {
        int v = g.at(p);
        if (color[v] == 1) {           // 撞到"在栈中"的点 => 找到回边 => 有环
            cycle.clear();
            cycle.push_back(v);        // 环的起点
            cycle.push_back(u);        // 沿路径往回收集，直到 v 为止
            for (int x = post.back(); x != v; x = post.back()) {
                // post 暂存当前路径，用于回溯环路径
                cycle.push_back(x);
                post.pop_back();
            }
            reverse(cycle.begin(), cycle.end());
            return false;              // 发现环，终止
        }
        if (color[v] == 0 && !dfs(v, g, color, post, cycle)) return false;
    }
    color[u] = 2;
    post.push_back(u);                 // 完成时间：后序记录
    return true;
}


bool dfsSort(const CSRGraph& g, vector<int>& order,
             vector<int>& cycle) {
    vector<int> color(g.n(), 0), post;
    order.clear(); cycle.clear();

    for (int v = 0; v < g.n(); ++v)
        if (color[v] == 0 && !dfs(v, g, color, post, cycle)) return false;

    order.assign(post.rbegin(), post.rend());  // 后序的逆序 = 拓扑序
    return true;
}

}
