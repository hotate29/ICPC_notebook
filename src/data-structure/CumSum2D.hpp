// 二次元累積和 (0-indexed, 半開区間 [r1, r2) x [c1, c2))
template<class T = ll> struct CumSum2D {
   int h, w;
   V<V<T>> s;
   CumSum2D(int h_, int w_) : h(h_), w(w_), s(h_ + 1, V<T>(w_ + 1, 0)) {}
   CumSum2D(const V<V<T>>& a) : CumSum2D(sz(a), a.empty() ? 0 : sz(a[0])) {
      rep(i, 0, h) rep(j, 0, w) s[i + 1][j + 1] = a[i][j];
      build();
   }
   void add(int r, int c, T x) { s[r + 1][c + 1] += x; }  // build() 前に呼ぶ
   void build() {
      rep(i, 0, h) rep(j, 0, w) s[i + 1][j + 1] += s[i + 1][j] + s[i][j + 1] - s[i][j];
   }
   T sum(int r1, int c1, int r2, int c2) const {  // [r1, r2) x [c1, c2)
      return s[r2][c2] - s[r1][c2] - s[r2][c1] + s[r1][c1];
   }
};
