// 決定的 Miller-Rabin 素数判定 (64bit 非負整数まで正確): O(log^2 N)
uint64_t mod_pow64(uint64_t a, uint64_t e, uint64_t mod) {
   uint64_t r = 1;
   for(a %= mod; e > 0; e >>= 1, a = (__uint128_t)a * a % mod)
      if(e & 1) r = (__uint128_t)r * a % mod;
   return r;
}
bool miller_rabin(uint64_t n) {
   if(n < 2) return false;
   if(n % 2 == 0) return n == 2;
   uint64_t d = n - 1;
   int s = __builtin_ctzll(d);
   d >>= s;
   for(uint64_t a : {2ULL, 325ULL, 9375ULL, 28178ULL, 450775ULL, 9780504ULL, 1795265022ULL}) {
      if(a % n == 0) continue;
      uint64_t x = mod_pow64(a, d, n);
      if(x == 1 || x == n - 1) continue;
      bool comp = true;
      rep(r, 1, s) {
         x = (__uint128_t)x * x % n;
         if(x == n - 1) {
            comp = false;
            break;
         }
      }
      if(comp) return false;
   }
   return true;
}
