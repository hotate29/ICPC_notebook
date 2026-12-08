// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/graph/Dijkstra.hpp"
#include "src/graph/BellmanFord.hpp"
#include "src/graph/WarshallFloyd.hpp"

int main() {
   // Dijkstra vs Warshall-Floyd
   int n = 6;
   V<V<pair<int, ll>>> g(n);
   V<V<ll>> wf(n, V<ll>(n, INF));
   rep(i, 0, n) wf[i][i] = 0;
   V<tuple<int, int, ll>> es = {{0, 1, 2}, {0, 2, 5}, {1, 2, 1}, {1, 3, 4}, {2, 3, 1}, {3, 4, 3}};
   for(auto [u, v, w] : es) g[u].push_back({v, w}), chmin(wf[u][v], w);
   warshall_floyd(wf);
   auto d = dijkstra(g, 0);
   rep(i, 0, n) assert(d[i] == wf[0][i]);
   assert(d[5] == INF);

   // Bellman-Ford with negative cycle propagation: 0 -> 1 -> 2 -> 1 (cycle -1), 2 -> 3, 0 -> 4
   V<tuple<int, int, ll>> nes = {{0, 1, 1}, {1, 2, 1}, {2, 1, -3}, {2, 3, 5}, {0, 4, 7}};
   auto bd = bellman_ford(6, nes, 0);
   assert(bd[0] == 0 && bd[1] == -INF && bd[2] == -INF && bd[3] == -INF && bd[4] == 7 && bd[5] == INF);
   return 0;
}
