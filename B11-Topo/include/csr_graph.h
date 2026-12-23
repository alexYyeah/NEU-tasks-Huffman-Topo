#pragma once

#include <vector>
#include <utility>

namespace b11 {

using Edge = std::pair<int, int>;

class CSRGraph {
public:
    void build(int n, const std::vector<Edge>& edges);
    int n() const;
    int m() const;
    int begin(int u) const;
    int end(int u) const;
    int at(int p) const;

private:
    int n_{};
    std::vector<int> h_, list_;
};

}
