// 木の直径とパス復元 (重み付き木対応): O(N)
// g[u] = {{to, cost}, ...}。返り値: {直径の長さ, 直径上の頂点列}
pair<ll, V<int>> tree_diameter(const V<V<pair<int, ll>>>& g) {
   int n = sz(g);
   auto bfs = [&](int s) {
      V<ll> d(n, -1);
      V<int> par(n, -1);
      queue<int> q;
      d[s] = 0, q.push(s);
      int far = s;
      while(!q.empty()) {
         int u = q.front();
         q.pop();
         if(d[u] > d[far]) far = u;
         for(auto [v, w] : g[u])
            if(d[v] == -1) d[v] = d[u] + w, par[v] = u, q.push(v);
      }
      return tuple{far, d[far], par};
   };
   auto [u, d1, p1] = bfs(0);
   auto [v, diam, par] = bfs(u);
   V<int> path;
   for(int cur = v; cur != -1; cur = par[cur]) path.push_back(cur);
   return {diam, path};
}
