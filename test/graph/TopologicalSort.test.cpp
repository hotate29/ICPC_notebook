// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/graph/TopologicalSort.hpp"

int main() {
   V<V<int>> dag(4);
   dag[0] = {1, 2}, dag[1] = {3}, dag[2] = {3};
   auto ord = topological_sort(dag);
   assert(sz(ord) == 4);
   V<int> pos(4);
   rep(i, 0, 4) pos[ord[i]] = i;
   rep(u, 0, 4) each(v, dag[u]) assert(pos[u] < pos[v]);

   V<V<int>> cyc(3);
   cyc[0] = {1}, cyc[1] = {2}, cyc[2] = {0};
   assert(sz(topological_sort(cyc)) < 3);
   return 0;
}
