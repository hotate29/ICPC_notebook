// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/graph/SCC.hpp"

int main() {
   mt19937_64 rnd(6);
   rep(tc, 0, 50) {
      int n = 1 + rnd() % 18, m = rnd() % 40;
      SCC scc(n);
      V<V<int>> reach(n, V<int>(n, 0));
      rep(i, 0, n) reach[i][i] = 1;
      rep(i, 0, m) {
         int u = rnd() % n, v = rnd() % n;
         scc.add_edge(u, v), reach[u][v] = 1;
      }
      rep(k, 0, n) rep(i, 0, n) rep(j, 0, n) reach[i][j] |= (reach[i][k] && reach[k][j]);
      auto [k, id] = scc.scc_ids();
      auto groups = scc.scc();
      assert(sz(groups) == k);
      rep(u, 0, n) rep(v, 0, n) assert((id[u] == id[v]) == (reach[u][v] && reach[v][u]));
      rep(u, 0, n) each(v, scc.g[u]) assert(id[u] <= id[v]);
   }
   return 0;
}
