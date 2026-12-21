#pragma once
#include "csr_graph.h"
#include <vector>
using namespace std;
using namespace b11;

namespace b11 {
bool topoSort(const CSRGraph& graph, vector<int> indeg, vector<int>& order);

bool dfs(int u, const CSRGraph& g, vector<int>& color,
         vector<int>& post, vector<int>& cycle);

bool dfsSort(const CSRGraph& g, vector<int>& order,
             vector<int>& cycle);
}
