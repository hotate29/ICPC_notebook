// 掃き出し法 (Gauss-Jordan: 実数 / mm 両対応)
// is_ext=true なら拡大係数行列 (最終列はピボットにしない)。rank を返す
template<class T> bool gj_zero(const T& v) {
   if constexpr(is_floating_point_v<T>) return fabs(v) < 1e-9;
   else if constexpr(requires { v.x; }) return v.x == 0;
   else return v == T(0);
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

// XOR 基底 (降順保持: 最大 XOR・線形独立判定)
struct XorBasis {
   V<ll> b;
   bool add(ll x) {
      each(v, b) x = min(x, x ^ v);
      if(!x) return false;
      b.push_back(x);
      sort(b.rbegin(), b.rend());
      return true;
   }
   ll max_xor(ll x = 0) const {
      each(v, b) x = max(x, x ^ v);
      return x;
   }
};

// F2 掃き出し法 (bitset): A は m x n (is_ext=true なら最終列が定数項)
template<int W> int gauss_f2(V<bitset<W>>& a, int n, bool is_ext = false) {
   int m = sz(a), r = 0;
   rep(col, 0, n - is_ext) {
      int piv = -1;
      rep(row, r, m) if(a[row][col]) {
         piv = row;
         break;
      }
      if(piv == -1) continue;
      swap(a[r], a[piv]);
      rep(i, 0, m) if(i != r && a[i][col]) a[i] ^= a[r];
      r++;
   }
   return r;
}
