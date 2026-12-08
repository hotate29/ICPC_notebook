// ACL 互換遅延セグメント木 (0-indexed, 半開区間 [l, r))
template<class S, S (*op)(S, S), S (*e)(), class F, S (*mp)(F, S), F (*comp)(F, F), F (*id)()> struct LazySegTree {
   int n, s, lg;
   V<S> d;
   V<F> lz;
   LazySegTree(int n_ = 0) : LazySegTree(V<S>(n_, e())) {}
   LazySegTree(const V<S>& v) : n(sz(v)), s(1), lg(0) {
      while(s < n) s <<= 1, lg++;
      d.assign(2 * s, e()), lz.assign(s, id());
      rep(i, 0, n) d[s + i] = v[i];
      for(int i = s - 1; i >= 1; i--) update(i);
   }
   void update(int k) { d[k] = op(d[2 * k], d[2 * k + 1]); }
   void all_apply(int k, F f) {
      d[k] = mp(f, d[k]);
      if(k < s) lz[k] = comp(f, lz[k]);
   }
   void push(int k) { all_apply(2 * k, lz[k]), all_apply(2 * k + 1, lz[k]), lz[k] = id(); }
   void set(int p, S x) {
      p += s;
      for(int i = lg; i >= 1; i--) push(p >> i);
      d[p] = x;
      for(int i = 1; i <= lg; i++) update(p >> i);
   }
   S get(int p) {
      p += s;
      for(int i = lg; i >= 1; i--) push(p >> i);
      return d[p];
   }
   S operator[](int p) { return get(p); }
   S prod(int l, int r) {
      if(l == r) return e();
      l += s, r += s;
      for(int i = lg; i >= 1; i--) {
         if(((l >> i) << i) != l) push(l >> i);
         if(((r >> i) << i) != r) push((r - 1) >> i);
      }
      S sml = e(), smr = e();
      for(; l < r; l >>= 1, r >>= 1) {
         if(l & 1) sml = op(sml, d[l++]);
         if(r & 1) smr = op(d[--r], smr);
      }
      return op(sml, smr);
   }
   S all_prod() const { return d[1]; }
   void apply(int p, F f) {
      p += s;
      for(int i = lg; i >= 1; i--) push(p >> i);
      d[p] = mp(f, d[p]);
      for(int i = 1; i <= lg; i++) update(p >> i);
   }
   void apply(int l, int r, F f) {
      if(l == r) return;
      l += s, r += s;
      for(int i = lg; i >= 1; i--) {
         if(((l >> i) << i) != l) push(l >> i);
         if(((r >> i) << i) != r) push((r - 1) >> i);
      }
      int l2 = l, r2 = r;
      for(; l < r; l >>= 1, r >>= 1) {
         if(l & 1) all_apply(l++, f);
         if(r & 1) all_apply(--r, f);
      }
      l = l2, r = r2;
      for(int i = 1; i <= lg; i++) {
         if(((l >> i) << i) != l) update(l >> i);
         if(((r >> i) << i) != r) update((r - 1) >> i);
      }
   }
   template<class G> int max_right(int l, G g) {
      if(l == n) return n;
      l += s;
      for(int i = lg; i >= 1; i--) push(l >> i);
      S sm = e();
      do {
         while(~l & 1) l >>= 1;
         if(!g(op(sm, d[l]))) {
            while(l < s) {
               push(l), l <<= 1;
               if(g(op(sm, d[l]))) sm = op(sm, d[l++]);
            }
            return l - s;
         }
         sm = op(sm, d[l++]);
      } while((l & -l) != l);
      return n;
   }
   template<class G> int min_left(int r, G g) {
      if(!r) return 0;
      r += s;
      for(int i = lg; i >= 1; i--) push((r - 1) >> i);
      S sm = e();
      do {
         r--;
         while(r > 1 && (r & 1)) r >>= 1;
         if(!g(op(d[r], sm))) {
            while(r < s) {
               push(r), r = 2 * r + 1;
               if(g(op(d[r], sm))) sm = op(d[r--], sm);
            }
            return r + 1 - s;
         }
         sm = op(d[r], sm);
      } while((r & -r) != r);
      return 0;
   }
};
