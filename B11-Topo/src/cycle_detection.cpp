#include "cycle_detection.h"
#include <stack>
using namespace std;
using namespace b11;

namespace b11{
bool hasCycle(const CSRGraph& g, const vector<int>& indeg) {
    vector<int> tmp;
    return !topoSort(g, indeg, tmp);  
}
}
// TODO: 环检测。
