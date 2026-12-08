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
