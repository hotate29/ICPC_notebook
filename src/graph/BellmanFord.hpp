// Bellman-Ford 法 (負辺可・負閉路伝播対応): O(VE)
// edges = {{from, to, cost}, ...}。到達不能は INF、負閉路経由で -∞ は -INF
V<ll> bellman_ford(int n, const V<tuple<int, int, ll>>& edges, int s) {
   V<ll> d(n, INF);
   d[s] = 0;
   rep(it, 0, n - 1) {
      bool upd = false;
      for(auto [u, v, w] : edges)
         if(d[u] < INF && chmin(d[v], d[u] + w)) upd = true;
      if(!upd) return d;
   }
   rep(it, 0, n) {
      for(auto [u, v, w] : edges) {
         if(d[u] == INF) continue;
         if(d[u] == -INF || d[u] + w < d[v]) d[v] = -INF;
      }
   }
   return d;
}
