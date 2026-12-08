// 強連結成分分解 (Tarjan, ACL 互換, トポロジカル順)
struct SCC {
   int n;
   V<V<int>> g;
   SCC(int n_ = 0) : n(n_), g(n_) {}
   void add_edge(int u, int v) { g[u].push_back(v); }
   pair<int, V<int>> scc_ids() const {
      int now = 0, k = 0;
      V<int> st, low(n), ord(n, -1), ids(n);
      auto dfs = [&](auto&& self, int v) -> void {
         low[v] = ord[v] = now++;
         st.push_back(v);
         each(u, g[v]) {
            if(ord[u] == -1) self(self, u), chmin(low[v], low[u]);
            else chmin(low[v], ord[u]);  // 確定済みは ord[u]=n なので無視される
         }
         if(low[v] == ord[v]) {
            while(true) {
               int u = st.back();
               st.pop_back();
               ord[u] = n, ids[u] = k;
               if(u == v) break;
            }
            k++;
         }
      };
      rep(i, 0, n) if(ord[i] == -1) dfs(dfs, i);
      each(x, ids) x = k - 1 - x;
      return {k, ids};
   }
   V<V<int>> scc() const {
      auto [k, ids] = scc_ids();
      V<V<int>> res(k);
      rep(i, 0, n) res[ids[i]].push_back(i);
      return res;
   }
};
