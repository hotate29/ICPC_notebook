// 2-SAT (ACL 互換, 要 SCC.hpp)
struct TwoSAT {
   int n;
   V<bool> ans;
   SCC scc;
   TwoSAT(int n_ = 0) : n(n_), ans(n_), scc(2 * n_) {}
   // (x_i == f) OR (x_j == g) を追加
   void add_clause(int i, bool f, int j, bool g) {
      scc.add_edge(2 * i + (f ? 0 : 1), 2 * j + (g ? 1 : 0));
      scc.add_edge(2 * j + (g ? 0 : 1), 2 * i + (f ? 1 : 0));
   }
   bool satisfiable() {
      auto id = scc.scc_ids().second;
      rep(i, 0, n) {
         if(id[2 * i] == id[2 * i + 1]) return false;
         ans[i] = id[2 * i] < id[2 * i + 1];
      }
      return true;
   }
};
