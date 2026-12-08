// 二項係数 (要 modint.hpp の mm): 前計算 O(N), クエリ O(1)
template<class M = mm> struct Comb {
   V<M> f, fi;
   Comb(int n) : f(n + 1, 1), fi(n + 1, 1) {
      rep(i, 1, n + 1) f[i] = f[i - 1] * i;
      fi[n] = f[n].inv();
      for(int i = n; i >= 1; i--) fi[i - 1] = fi[i] * i;
   }
   M C(int n, int r) const { return (r < 0 || r > n) ? 0 : f[n] * fi[r] * fi[n - r]; }
   M P(int n, int r) const { return (r < 0 || r > n) ? 0 : f[n] * fi[n - r]; }
   M H(int n, int r) const { return (n == 0 && r == 0) ? 1 : C(n + r - 1, r); }
};
