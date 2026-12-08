// Pollard's Rho 高速素因数分解 (要 MillerRabin.hpp): 期待 O(N^{1/4})
// 昇順ソート済みの素因数リストを返す (重複あり: 例 12 -> {2, 2, 3})
uint64_t pollard_find(uint64_t n) {
   if(n % 2 == 0) return 2;
   for(uint64_t c = 1;; c++) {
      auto f = [&](uint64_t x) -> uint64_t { return ((__uint128_t)x * x + c) % n; };
      uint64_t x = 0, y = 0, q = 1, g = 1, ys = 0;
      for(int r = 1; g == 1; r <<= 1) {
         x = y;
         rep(i, 0, r) y = f(y);
         for(int k = 0; k < r && g == 1; k += 128) {
            ys = y;
            int lim = min(128, r - k);
            rep(i, 0, lim) y = f(y), q = (__uint128_t)q * (x > y ? x - y : y - x) % n;
            g = gcd(q, n);
         }
      }
      if(g == n) do {
            ys = f(ys), g = gcd(x > ys ? x - ys : ys - x, n);
         } while(g == 1);
      if(g != n) return g;
   }
}
V<uint64_t> pollard_factor(uint64_t n) {
   if(n <= 1) return {};
   if(miller_rabin(n)) return {n};
   uint64_t d = pollard_find(n);
   auto a = pollard_factor(d), b = pollard_factor(n / d);
   a.insert(a.end(), b.begin(), b.end());
   sort(a.begin(), a.end());
   return a;
}
