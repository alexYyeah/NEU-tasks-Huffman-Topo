#include "topo_sort.h"
#include <stdexcept>
#include "topo.h.cpp"
#include <stack>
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
    return static_cast<int>(order.size()) == g.n();   
}

}
