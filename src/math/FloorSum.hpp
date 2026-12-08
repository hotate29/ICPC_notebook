// Floor Sum (ACL 準拠引数順, 負の a, b 対応): sum_{i=0}^{n-1} floor((a*i + b) / m)
// 制約: n >= 0, m >= 1。計算量 O(log m)
ll floor_sum(ll n, ll m, ll a, ll b) {
   __int128 ans = 0;
   if(a < 0) {
      ll a2 = (a % m + m) % m;
      ans -= (__int128)n * (n - 1) / 2 * ((a2 - a) / m);
      a = a2;
   }
   if(b < 0) {
      ll b2 = (b % m + m) % m;
      ans -= (__int128)n * ((b2 - b) / m);
      b = b2;
   }
   while(true) {
      if(a >= m) ans += (__int128)n * (n - 1) / 2 * (a / m), a %= m;
      if(b >= m) ans += (__int128)n * (b / m), b %= m;
      __int128 y = (__int128)a * n + b;
      if(y < m) break;
      n = ll(y / m), b = ll(y % m);
      swap(m, a);
   }
   return ll(ans);
}
