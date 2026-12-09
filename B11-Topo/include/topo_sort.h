#pragma once
#include "csr_graph.h"
namespace b11 {
bool topoSort(const CSRGraph& graph, std::vector<int> indeg, std::vector<int>& order);
}
