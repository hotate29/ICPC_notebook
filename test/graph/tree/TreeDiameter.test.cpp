// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/graph/tree/TreeDiameter.hpp"

int main() {
   // Tree: 0-1(3), 1-2(4), 1-3(2), 3-4(5) -> diameter 2-1-3-4 = 4+2+5 = 11
   V<V<pair<int, ll>>> g(5);
   auto add = [&](int u, int v, ll w) { g[u].push_back({v, w}), g[v].push_back({u, w}); };
   add(0, 1, 3), add(1, 2, 4), add(1, 3, 2), add(3, 4, 5);
   auto [diam, path] = tree_diameter(g);
   assert(diam == 11 && sz(path) == 4);
   assert((path.front() == 2 && path.back() == 4) || (path.front() == 4 && path.back() == 2));
   return 0;
}
