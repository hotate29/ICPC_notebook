// Dijkstra 法 (非負辺): O((V + E) log V)
// g[u] = {{to, cost}, ...}
V<ll> dijkstra(const V<V<pair<int, ll>>>& g, int s) {
   int n = sz(g);
   V<ll> d(n, INF);
   priority_queue<pair<ll, int>, V<pair<ll, int>>, greater<>> pq;
   d[s] = 0, pq.push({0, s});
   while(!pq.empty()) {
      auto [du, u] = pq.top();
      pq.pop();
      if(d[u] < du) continue;
      for(auto [v, w] : g[u])
         if(chmin(d[v], du + w)) pq.push({d[v], v});
   }
   return d;
}

// Bellman-Ford 法 (負辺可・負閉路伝播対応): O(VE)
// edges = {{from, to, cost}, ...}
// 到達不能は INF、負閉路経由でいくらでも小さくできる頂点は -INF
V<ll> bellman_ford(int n, const V<tuple<int, int, ll>>& edges, int s) {
   V<ll> d(n, INF);
   d[s] = 0;
   rep(it, 0, n - 1) {
      bool upd = false;
      for(auto [u, v, w] : edges)
         if(d[u] < INF && chmin(d[v], d[u] + w)) upd = true;
      if(!upd) return d;
   }
   // 負閉路の影響を伝播 (最大 n 回で全到達可能頂点に広がる)
   rep(it, 0, n) {
      for(auto [u, v, w] : edges) {
         if(d[u] == INF) continue;
         if(d[u] == -INF || d[u] + w < d[v]) d[v] = -INF;
      }
   }
   return d;
}

// Warshall-Floyd 法 (全点対最短路): O(V^3)
// 初期値: d[i][i] = 0, 辺なし INF。負閉路判定は d[i][i] < 0
void warshall_floyd(V<V<ll>>& d) {
   int n = sz(d);
   rep(k, 0, n) rep(i, 0, n) if(d[i][k] < INF) rep(j, 0, n) if(d[k][j] < INF) chmin(d[i][j], d[i][k] + d[k][j]);
}
