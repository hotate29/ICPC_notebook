// Heavy-Light Decomposition (重軽分解): 構築 O(N), パスクエリ O(log N) 個の区間
// 頂点 v の位置は in[v]、部分木は半開区間 [in[v], out[v])
struct HLD {
   int n;
   V<V<int>> g;
   V<int> szs, dep, par, head, in, out;
   HLD(int n_ = 0) : n(n_), g(n_), szs(n_), dep(n_), par(n_, -1), head(n_), in(n_), out(n_) {}
   void add_edge(int u, int v) { g[u].push_back(v), g[v].push_back(u); }
   void build(int root = 0) {
      auto dfs_sz = [&](auto&& self, int v, int p) -> void {
         par[v] = p, szs[v] = 1;
         if(!g[v].empty() && g[v][0] == p) swap(g[v][0], g[v].back());
         each(to, g[v]) if(to != p) {
            dep[to] = dep[v] + 1;
            self(self, to, v);
            szs[v] += szs[to];
            if(szs[to] > szs[g[v][0]]) swap(to, g[v][0]);
         }
      };
      int t = 0;
      auto dfs_hld = [&](auto&& self, int v, int p) -> void {
         in[v] = t++;
         each(to, g[v]) if(to != p) {
            head[to] = (to == g[v][0] ? head[v] : to);
            self(self, to, v);
         }
         out[v] = t;
      };
      head[root] = root;
      dfs_sz(dfs_sz, root, -1);
      dfs_hld(dfs_hld, root, -1);
   }
   int lca(int u, int v) const {
      while(head[u] != head[v]) {
         if(in[u] < in[v]) swap(u, v);
         u = par[head[u]];
      }
      return in[u] < in[v] ? u : v;
   }
   int dist(int u, int v) const { return dep[u] + dep[v] - 2 * dep[lca(u, v)]; }
   // u-v パス上の各区間 [l, r) に f(l, r) を適用 (edge=true で辺属性: LCA を除く)
   template<class F> void path(int u, int v, bool edge, F f) const {
      while(head[u] != head[v]) {
         if(in[u] < in[v]) swap(u, v);
         f(in[head[u]], in[u] + 1);
         u = par[head[u]];
      }
      if(in[u] > in[v]) swap(u, v);
      if(in[u] + edge <= in[v]) f(in[u] + edge, in[v] + 1);
   }
   // 部分木 v の区間 [l, r) (edge=true で v 自身の辺を除く)
   pair<int, int> subtree(int v, bool edge = false) const { return {in[v] + edge, out[v]}; }
};
