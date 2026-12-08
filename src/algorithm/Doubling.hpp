// ダブリング (Functional Graph の K 回遷移 + モノイド和): 構築 O(N log K), クエリ O(log K)
// 遷移先が範囲外 (-1) の場合は終了。デフォルトは和 (重み付き遷移)
template<class T = ll> struct Doubling {
   int n, lg;
   V<V<int>> nxt;
   V<V<T>> val;
   Doubling(const V<int>& to, const V<T>& w, ll max_k)
       : n(sz(to)), lg(max(1, int(bit_width(uint64_t(max_k))))), nxt(lg, V<int>(n, -1)), val(lg, V<T>(n, 0)) {
      nxt[0] = to, val[0] = w;
      rep(k, 0, lg - 1) rep(i, 0, n) {
         int m = nxt[k][i];
         if(m == -1) nxt[k + 1][i] = -1, val[k + 1][i] = val[k][i];
         else nxt[k + 1][i] = nxt[k][m], val[k + 1][i] = val[k][i] + val[k][m];
      }
   }
   // 頂点 s から k 回遷移したときの {到達頂点, 重み和}
   pair<int, T> query(int s, ll k) const {
      T sum = 0;
      rep(b, 0, lg) if(s != -1 && (k >> b & 1)) sum += val[b][s], s = nxt[b][s];
      return {s, sum};
   }
};
