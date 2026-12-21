#pragma once
#include "csr_graph.h"
#include <vector>
using namespace std;
namespace b11 {
bool topoSort(const CSRGraph& graph, vector<int> indeg, vector<int>& order);
}
