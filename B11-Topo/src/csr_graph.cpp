#include "csr_graph.h"
#include <stdexcept>
namespace b11 {
void CSRGraph::build(int, const std::vector<Edge>&) { throw std::logic_error("TODO: CSR build"); }
int CSRGraph::n() const { return n_; }
int CSRGraph::m() const { return static_cast<int>(list_.size()); }
int CSRGraph::begin(int u) const { return h_.at(u); }
int CSRGraph::end(int u) const { return h_.at(u+1); }
int CSRGraph::at(int p) const { return list_.at(p); }
}
