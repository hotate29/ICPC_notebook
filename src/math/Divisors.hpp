// 約数列挙 (昇順) O(sqrt(N))
V<ll> divisors(ll n) {
   V<ll> lo, hi;
   for(ll i = 1; i * i <= n; i++) {
      if(n % i == 0) {
         lo.push_back(i);
         if(i * i != n) hi.push_back(n / i);
      }
   }
   lo.insert(lo.end(), hi.rbegin(), hi.rend());
   return lo;
}
