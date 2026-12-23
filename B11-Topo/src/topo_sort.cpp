#include "topo_sort.h"
#include <stdexcept>
#include <stack>
#include <vector>
#include <algorithm>
using namespace std;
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
         vector<int>& path, vector<int>& post, vector<int>& cycle) {
    color[u] = 1;
    path.push_back(u);                       // 进入 u：记录当前递归路径

    for (int p = g.begin(u); p < g.end(u); ++p) {
        int v = g.at(p);
        if (color[v] == 1) {                 // 回边：v 必在 path 上
            cycle.clear();
            for (int i = (int)path.size() - 1; ; --i) {
                cycle.push_back(path[i]);
                if (path[i] == v) break;     // 收集到环起点 v（含）为止
            }
            reverse(cycle.begin(), cycle.end());  // 得到 v -> ... -> u
            return false;
        }
        if (color[v] == 0 && !dfs(v, g, color, path, post, cycle))
            return false;
    }

    color[u] = 2;
    path.pop_back();                         // u 结束：弹出路径
    post.push_back(u);                       // 后序记录照常保留（拓扑排序用）
    return true;
}




bool dfsSort(const CSRGraph& g, vector<int>& order,
             vector<int>& cycle) {
    vector<int> color(g.n(), 0), path, post;
    order.clear(); cycle.clear();

    for (int v = 0; v < g.n(); ++v)
        if (color[v] == 0 && !dfs(v, g, color, path, post, cycle)) return false;

    order.assign(post.rbegin(), post.rend());  // 后序的逆序 = 拓扑序
    return true;
}

}
