// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/graph/LowLink.hpp"

int main() {
   LowLink llk(6);
   for(auto [u, v] : V<pair<int, int>>{{0, 1}, {1, 2}, {2, 0}, {2, 3}, {3, 4}, {3, 4}, {4, 5}}) llk.add_edge(u, v);
   llk.build();
   sort(llk.bridges.begin(), llk.bridges.end());
   assert((llk.bridges == V<pair<int, int>>{{2, 3}, {4, 5}}));
   sort(llk.aps.begin(), llk.aps.end());
   assert((llk.aps == V<int>{2, 3, 4}));
   int c = llk.two_edge_cc();
   assert(c == 3);
   assert(llk.comp[0] == llk.comp[1] && llk.comp[1] == llk.comp[2]);
   assert(llk.comp[3] == llk.comp[4]);
   assert(llk.comp[2] != llk.comp[3] && llk.comp[4] != llk.comp[5]);
   return 0;
}
