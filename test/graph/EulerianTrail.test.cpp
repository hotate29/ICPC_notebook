// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/graph/EulerianTrail.hpp"

int main() {
   // Directed Eulerian path: 0 -> 1 -> 2 -> 0 -> 2
   {
      V<pair<int, int>> es = {{0, 1}, {1, 2}, {2, 0}, {0, 2}};
      auto [vs, eids] = eulerian_trail(3, es, true);
      assert(sz(vs) == 5 && sz(eids) == 4);
      V<int> used(4);
      rep(i, 0, 4) {
         assert(!used[eids[i]]);
         used[eids[i]] = 1;
         assert(es[eids[i]].first == vs[i] && es[eids[i]].second == vs[i + 1]);
      }
   }
   // Undirected Eulerian circuit (triangle + double edge)
   {
      V<pair<int, int>> es = {{0, 1}, {1, 2}, {2, 0}, {0, 1}, {1, 0}};
      auto [vs, eids] = eulerian_trail(3, es, false);
      assert(sz(vs) == 6 && sz(eids) == 5);
      rep(i, 0, 5) {
         auto [u, v] = es[eids[i]];
         assert((u == vs[i] && v == vs[i + 1]) || (v == vs[i] && u == vs[i + 1]));
      }
   }
   // Impossible (disconnected edges)
   {
      auto [vs, eids] = eulerian_trail(4, {{0, 1}, {2, 3}}, false);
      assert(vs.empty() && eids.empty());
   }
   return 0;
}
