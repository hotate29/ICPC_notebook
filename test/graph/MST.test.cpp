// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/data-structure/UnionFind.hpp"
#include "src/graph/MST.hpp"

int main() {
   // 0-1(4), 0-2(1), 1-2(2), 1-3(5), 2-3(3) -> MST uses 0-2(1), 1-2(2), 2-3(3) = 6
   V<tuple<int, int, ll>> es = {{0, 1, 4}, {0, 2, 1}, {1, 2, 2}, {1, 3, 5}, {2, 3, 3}};
   auto [cost, used] = kruskal(4, es);
   assert(cost == 6 && sz(used) == 3);
   assert((used == V<int>{1, 2, 4}));

   // Disconnected graph -> spanning forest
   auto [fcost, fused] = kruskal(5, es);
   assert(fcost == 6 && sz(fused) == 3);
   return 0;
}
