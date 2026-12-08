// 素因数分解 O(sqrt(N)): {素因数, 指数} の列を返す
V<pair<ll, int>> factorize(ll n) {
   V<pair<ll, int>> res;
   for(ll i = 2; i * i <= n; i++) {
      if(n % i == 0) {
         int cnt = 0;
         while(n % i == 0) n /= i, cnt++;
         res.push_back({i, cnt});
      }
   }
   if(n > 1) res.push_back({n, 1});
   return res;
}
