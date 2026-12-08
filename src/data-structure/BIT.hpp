struct BIT {
   V<ll> a;
   BIT(ll n) : a(n + 1) {}
   void add(ll i, ll x) {  // A[i] += x
      for(i++; i < sz(a); i += i & -i) a[i] += x;
   }
   ll sum(ll r) {
      ll s = 0;
      for(; r; r -= r & -r) s += a[r];
      return s;
   }
   ll sum(ll l, ll r) {  // sum of A[l, r)
      return sum(r) - sum(l);
   }
   // 最小の i (0 <= i <= n) s.t. sum(i + 1) >= w (要素非負、全和 < w なら n)
   ll lower_bound(ll w) {
      if(w <= 0) return 0;
      ll x = 0, n = sz(a) - 1;
      for(ll k = bit_floor(size_t(max(n, 1LL))); k; k >>= 1)
         if(x + k <= n && a[x + k] < w) w -= a[x + k], x += k;
      return x;
   }
};
