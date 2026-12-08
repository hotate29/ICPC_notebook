// LowLink: 橋・関節点・二辺連結成分分解 (多重辺・非連結対応)
struct LowLink {
   int n, m = 0;
   V<V<pair<int, int>>> g;  // {to, edge_id}
   V<int> ord, low, aps, comp;
   V<pair<int, int>> bridges;  // {u, v} (u < v)
   LowLink(int n_) : n(n_), g(n_), ord(n_, -1), low(n_), comp(n_, -1) {}
   void add_edge(int u, int v) {
      g[u].push_back({v, m});
      g[v].push_back({u, m++});
   }
   void build() {
      int k = 0;
      auto dfs = [&](auto&& self, int v, int pe) -> void {
         ord[v] = low[v] = k++;
         bool is_ap = false;
         int cnt = 0;
         for(auto [to, eid] : g[v]) {
            if(eid == pe) continue;
            if(ord[to] == -1) {
               cnt++;
               self(self, to, eid);
               chmin(low[v], low[to]);
               if(pe != -1 && ord[v] <= low[to]) is_ap = true;
               if(ord[v] < low[to]) bridges.push_back(minmax(v, to));
            } else chmin(low[v], ord[to]);
         }
         if(pe == -1 && cnt >= 2) is_ap = true;
         if(is_ap) aps.push_back(v);
      };
      rep(i, 0, n) if(ord[i] == -1) dfs(dfs, i, -1);
   }
   // build() 後に呼ぶ。各頂点の二辺連結成分 ID を comp に設定し成分数を返す
   int two_edge_cc() {
      int c = 0;
      auto dfs = [&](auto&& self, int v, int cid) -> void {
         comp[v] = cid;
         for(auto [to, eid] : g[v]) {
            if(comp[to] != -1 || ord[v] < low[to] || ord[to] < low[v]) continue;
            self(self, to, cid);
         }
      };
      rep(i, 0, n) if(comp[i] == -1) dfs(dfs, i, c++);
      return c;
   }
};
