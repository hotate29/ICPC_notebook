// 最長増加部分列 (LIS) の添字列を復元 O(N log N)
// strict=true: 狭義単調増加 (<), strict=false: 広義単調増加 (<=)
template<class T> V<int> lis(const V<T>& a, bool strict = true) {
   int n = sz(a);
   V<T> dp;
   V<int> id, pre(n, -1);
   rep(i, 0, n) {
      auto it = strict ? lower_bound(dp.begin(), dp.end(), a[i]) : upper_bound(dp.begin(), dp.end(), a[i]);
      int p = it - dp.begin();
      if(it == dp.end()) dp.push_back(a[i]), id.push_back(i);
      else *it = a[i], id[p] = i;
      if(p > 0) pre[i] = id[p - 1];
   }
   V<int> res;
   for(int i = id.empty() ? -1 : id.back(); i != -1; i = pre[i]) res.push_back(i);
   reverse(res.begin(), res.end());
   return res;
}
// 転倒数 (要 BIT.hpp, Compress.hpp): i < j && a[i] > a[j] の組数 O(N log N)
// Compress<ll> c(a); BIT bit(c.size()); ll inv = 0;
// rep(i, 0, sz(a)) { int x = c.get(a[i]); inv += i - bit.sum(x + 1); bit.add(x, 1); }
