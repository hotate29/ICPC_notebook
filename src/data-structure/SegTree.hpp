// ACL 互換セグメント木 (0-indexed, 半開区間 [l, r))
template<class S, S (*op)(S, S), S (*e)()> struct SegTree {
   int n, s, lg;
   V<S> d;
   SegTree(int n_ = 0) : SegTree(V<S>(n_, e())) {}
   SegTree(const V<S>& v) : n(sz(v)), s(1), lg(0) {
      while(s < n) s <<= 1, lg++;
      d.assign(2 * s, e());
      rep(i, 0, n) d[s + i] = v[i];
      for(int i = s - 1; i >= 1; i--) update(i);
   }
   void update(int k) { d[k] = op(d[2 * k], d[2 * k + 1]); }
   void set(int p, S x) {
      d[p += s] = x;
      for(int i = 1; i <= lg; i++) update(p >> i);
   }
   S get(int p) const { return d[p + s]; }
   S operator[](int p) const { return d[p + s]; }
   S prod(int l, int r) const {
      S sml = e(), smr = e();
      for(l += s, r += s; l < r; l >>= 1, r >>= 1) {
         if(l & 1) sml = op(sml, d[l++]);
         if(r & 1) smr = op(d[--r], smr);
      }
      return op(sml, smr);
   }
   S all_prod() const { return d[1]; }
   // 最大の r (l <= r <= n) s.t. f(prod(l, r)) == true
   template<class F> int max_right(int l, F f) const {
      if(l == n) return n;
      l += s;
      S sm = e();
      do {
         while(~l & 1) l >>= 1;
         if(!f(op(sm, d[l]))) {
            while(l < s) {
               l <<= 1;
               if(f(op(sm, d[l]))) sm = op(sm, d[l++]);
            }
            return l - s;
         }
         sm = op(sm, d[l++]);
      } while((l & -l) != l);
      return n;
   }
   // 最小の l (0 <= l <= r) s.t. f(prod(l, r)) == true
   template<class F> int min_left(int r, F f) const {
      if(!r) return 0;
      r += s;
      S sm = e();
      do {
         r--;
         while(r > 1 && (r & 1)) r >>= 1;
         if(!f(op(d[r], sm))) {
            while(r < s) {
               r = 2 * r + 1;
               if(f(op(d[r], sm))) sm = op(d[r--], sm);
            }
            return r + 1 - s;
         }
         sm = op(d[r], sm);
      } while((r & -r) != r);
      return 0;
   }
};
