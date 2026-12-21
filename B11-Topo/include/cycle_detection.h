#pragma once
#include "topo_sort.h"
#include <vector>
#include "csr_graph.h"

// TODO: 环检测 — 接口待团队评审。
namespace b11 {
      bool hasCycle(const CSRGraph& g, const std::vector<int>& indeg);
}
