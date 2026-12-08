// 全方位木 DP (Rerooting): O(N)
// merge(a, b): 子の寄与同士の結合 (可換モノイド), e(): 単位元
// add_edge(val, edge_cost, child): 子の部分木値に辺情報を乗せる
// add_root(val, v): 頂点 v 自身を根として確定させる
template<class T, class E = int> struct Rerooting {
   int n;
   V<V<pair<int, E>>> g;
   Rerooting(int n_) : n(n_), g(n_) {}
   void add_edge(int u, int v, E w = E{}) { g[u].push_back({v, w}), g[v].push_back({u, w}); }
   template<class Merge, class Id, class PutEdge, class PutRoot>
   V<T> solve(Merge merge, Id e, PutEdge put_edge, PutRoot put_root) const {
      V<T> sub(n, e()), ans(n, e());
      auto dfs1 = [&](auto&& self, int v, int p) -> void {
         T acc = e();
         for(auto [to, w] : g[v])
            if(to != p) self(self, to, v), acc = merge(acc, put_edge(sub[to], w, to));
         sub[v] = put_root(acc, v);
      };
      auto dfs2 = [&](auto&& self, int v, int p, T from_p) -> void {
         int deg = sz(g[v]);
         V<T> ch(deg);
         rep(i, 0, deg) {
            auto [to, w] = g[v][i];
            ch[i] = (to == p ? from_p : put_edge(sub[to], w, to));
         }
         V<T> pref(deg + 1, e()), suff(deg + 1, e());
         rep(i, 0, deg) pref[i + 1] = merge(pref[i], ch[i]);
         for(int i = deg - 1; i >= 0; i--) suff[i] = merge(ch[i], suff[i + 1]);
         ans[v] = put_root(pref[deg], v);
         rep(i, 0, deg) {
            auto [to, w] = g[v][i];
            if(to != p) self(self, to, v, put_edge(put_root(merge(pref[i], suff[i + 1]), v), w, v));
         }
      };
      if(n > 0) dfs1(dfs1, 0, -1), dfs2(dfs2, 0, -1, e());
      return ans;
   }
};
