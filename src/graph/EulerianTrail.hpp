// オイラー路・オイラー閉路 (Hierholzer 法, 有向・無向両対応): O(V + E)
// directed=true で有向、false で無向。返り値: {頂点列, 辺ID列} (存在しなければ {{}, {}})
pair<V<int>, V<int>> eulerian_trail(int n, const V<pair<int, int>>& edges, bool directed) {
   int m = sz(edges);
   if(m == 0) return {{0}, {}};
   V<V<pair<int, int>>> g(n);
   V<int> in(n), out(n);
   rep(i, 0, m) {
      auto [u, v] = edges[i];
      g[u].push_back({v, i}), out[u]++, in[v]++;
      if(!directed) g[v].push_back({u, i});
   }
   int s = -1, odd = 0, plus = 0, minus = 0;
   rep(i, 0, n) {
      if(directed) {
         if(out[i] - in[i] == 1) plus++, s = i;
         else if(in[i] - out[i] == 1) minus++;
         else if(in[i] != out[i]) return {{}, {}};
      } else if(sz(g[i]) & 1) odd++, s = i;
   }
   if(directed ? !((plus == 0 && minus == 0) || (plus == 1 && minus == 1)) : !(odd == 0 || odd == 2)) return {{}, {}};
   if(s == -1) rep(i, 0, n) if(!g[i].empty()) {
         s = i;
         break;
      }
   V<int> used(m), it(n), vs, es;
   auto dfs = [&](auto&& self, int v, int pe) -> void {
      while(it[v] < sz(g[v])) {
         auto [to, eid] = g[v][it[v]++];
         if(used[eid]) continue;
         used[eid] = 1;
         self(self, to, eid);
      }
      vs.push_back(v);
      if(pe != -1) es.push_back(pe);
   };
   dfs(dfs, s, -1);
   if(sz(es) != m) return {{}, {}};
   reverse(vs.begin(), vs.end()), reverse(es.begin(), es.end());
   return {vs, es};
}
