#pragma once
#include "csr_graph.h"
#include <vector>


namespace b11 {
bool topoSort(const CSRGraph& graph, const std::vector<int>& indeg, std::vector<int>& order);

bool dfs(int u, const CSRGraph& g, std::vector<int>& color,
         std::vector<int>& path, std::vector<int>& post, std::vector<int>& cycle);

bool dfsSort(const CSRGraph& g, std::vector<int>& order,
             std::vector<int>& cycle);
}
