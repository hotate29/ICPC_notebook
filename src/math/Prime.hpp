// 素数判定・約数列挙・素因数分解 O(sqrt(N))
bool is_prime(ll n) {
   if(n < 2) return false;
   for(ll i = 2; i * i <= n; i++)
      if(n % i == 0) return false;
   return true;
}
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

// 最小素因数 (SPF) 篩: 構築 O(N log log N), 素因数分解 O(log N)
struct Sieve {
   V<int> spf, primes;
   Sieve(int n) : spf(n + 1) {
      rep(i, 2, n + 1) {
         if(!spf[i]) spf[i] = i, primes.push_back(i);
         each(p, primes) {
            if(p > spf[i] || ll(i) * p > n) break;
            spf[i * p] = p;
         }
      }
   }
   bool is_prime(int x) const { return x >= 2 && spf[x] == x; }
   V<pair<int, int>> factor(int x) const {
      V<pair<int, int>> res;
      while(x > 1) {
         int p = spf[x], c = 0;
         while(x % p == 0) x /= p, c++;
         res.push_back({p, c});
      }
      return res;
   }
};
