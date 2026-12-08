// 線形篩 / 最小素因数 (SPF): 構築 O(N), 素数判定 O(1), 素因数分解 O(log N)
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
