// Dijkstra 法 (非負辺): O((V + E) log V), g[u] = {{to, cost}, ...}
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
