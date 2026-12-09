// 静的冪等クエリ (min / max / gcd 等): 構築 O(N log N), クエリ O(1)
template<class T, T (*op)(T, T)> struct SparseTable {
   V<V<T>> st;
   SparseTable() = default;
   SparseTable(const V<T>& v) {
      int n = sz(v), lg = n ? bit_width(size_t(n)) : 0;
      st.assign(lg, v);
      rep(k, 1, lg) rep(i, 0, n - (1 << k) + 1) st[k][i] = op(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
   }
   T prod(int l, int r) const {  // [l, r), l < r
      int k = bit_width(size_t(r - l)) - 1;
      return op(st[k][l], st[k][r - (1 << k)]);
   }
};
