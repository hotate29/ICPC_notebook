// 素数判定 O(sqrt(N))
bool is_prime(ll n) {
   if(n < 2) return false;
   for(ll i = 2; i * i <= n; i++)
      if(n % i == 0) return false;
   return true;
}
