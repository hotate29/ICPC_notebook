// Wavelet Matrix (非負整数列に対する静的区間クエリ O(log maxA))
// 負値がある場合は下駄を履かせるか Compress.hpp で座標圧縮する
struct WaveletMatrix {
   struct BV {
      V<uint64_t> b;
      V<int> s;
      BV(int n_ = 0) : b(n_ / 64 + 1), s(n_ / 64 + 1) {}
      void set(int i) { b[i >> 6] |= 1ULL << (i & 63); }
      void build() { rep(i, 0, sz(b) - 1) s[i + 1] = s[i] + __builtin_popcountll(b[i]); }
      int rank(int i) const { return s[i >> 6] + __builtin_popcountll(b[i >> 6] & ((1ULL << (i & 63)) - 1)); }
   };
   int n, lg;
   V<BV> bv;
   V<int> mid;
   WaveletMatrix(V<ll> v = {}) : n(sz(v)) {
      uint64_t mx = 0;
      each(x, v) chmax(mx, uint64_t(x));
      lg = mx ? __lg(mx) + 1 : 0;
      bv.assign(lg, BV(n)), mid.assign(lg, 0);
      for(int h = lg - 1; h >= 0; h--) {
         V<ll> zero, one;
         rep(i, 0, n) {
            if(v[i] >> h & 1) bv[h].set(i), one.push_back(v[i]);
            else zero.push_back(v[i]);
         }
         bv[h].build(), mid[h] = sz(zero);
         v = move(zero);
         v.insert(v.end(), one.begin(), one.end());
      }
   }
   // [l, r) で k 番目に小さい値 (0-indexed)
   ll kth_smallest(int l, int r, int k) const {
      ll res = 0;
      for(int h = lg - 1; h >= 0; h--) {
         int l0 = l - bv[h].rank(l), r0 = r - bv[h].rank(r);
         if(k < r0 - l0) l = l0, r = r0;
         else k -= r0 - l0, res |= 1LL << h, l = mid[h] + l - l0, r = mid[h] + r - r0;
      }
      return res;
   }
   ll kth_largest(int l, int r, int k) const { return kth_smallest(l, r, r - l - 1 - k); }
   // [l, r) で upper 未満の要素数
   int count_lt(int l, int r, ll upper) const {
      if(upper <= 0) return 0;
      if(lg < 63 && upper >= (1LL << lg)) return r - l;
      int res = 0;
      for(int h = lg - 1; h >= 0; h--) {
         int l0 = l - bv[h].rank(l), r0 = r - bv[h].rank(r);
         if(upper >> h & 1) res += r0 - l0, l = mid[h] + l - l0, r = mid[h] + r - r0;
         else l = l0, r = r0;
      }
      return res;
   }
   // [l, r) で lower <= x < upper な要素数
   int range_freq(int l, int r, ll lower, ll upper) const {
      return lower >= upper ? 0 : count_lt(l, r, upper) - count_lt(l, r, lower);
   }
   // [l, r) で upper 未満の最大値 (なければ -1)
   ll prev_value(int l, int r, ll upper) const {
      int c = count_lt(l, r, upper);
      return c ? kth_smallest(l, r, c - 1) : -1;
   }
   // [l, r) で lower 以上の最小値 (なければ -1)
   ll next_value(int l, int r, ll lower) const {
      int c = count_lt(l, r, lower);
      return c < r - l ? kth_smallest(l, r, c) : -1;
   }
};
