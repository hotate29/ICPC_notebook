// 掃き出し法 (Gauss-Jordan: 実数 / mm 両対応)
// is_ext=true なら拡大係数行列 (最終列はピボットにしない)。rank を返す
template<class T> bool gj_zero(const T& v) {
   if constexpr(is_floating_point_v<T>) return fabs(v) < 1e-9;
   else if constexpr(is_arithmetic_v<T>) return v == T(0);
   else return v.x == 0;
}
template<class T> int gauss_jordan(V<V<T>>& a, bool is_ext = false) {
   int m = sz(a), n = sz(a[0]), r = 0;
   rep(col, 0, n - is_ext) {
      int piv = -1;
      if constexpr(is_floating_point_v<T>) {
         T mx = 1e-9;
         rep(row, r, m) if(fabs(a[row][col]) > mx) mx = fabs(a[row][col]), piv = row;
      } else {
         rep(row, r, m) if(!gj_zero(a[row][col])) {
            piv = row;
            break;
         }
      }
      if(piv == -1) continue;
      swap(a[r], a[piv]);
      T inv = T(1) / a[r][col];
      rep(j, col, n) a[r][j] *= inv;
      rep(i, 0, m) if(i != r && !gj_zero(a[i][col])) {
         T fac = a[i][col];
         rep(j, col, n) a[i][j] -= a[r][j] * fac;
      }
      r++;
   }
   return r;
}
// Ax = b を解く。解なしなら {}、解があれば特解の 1 つを返す
template<class T> V<T> linear_eq(V<V<T>> a, const V<T>& b) {
   int m = sz(a), n = sz(a[0]);
   rep(i, 0, m) a[i].push_back(b[i]);
   int r = gauss_jordan(a, true);
   rep(i, r, m) if(!gj_zero(a[i][n])) return {};
   V<T> x(n, 0);
   rep(i, 0, r) rep(j, 0, n) if(!gj_zero(a[i][j])) {
      x[j] = a[i][n];
      break;
   }
   return x;
}
