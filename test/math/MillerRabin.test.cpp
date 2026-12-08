// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/math/IsPrime.hpp"
#include "src/math/MillerRabin.hpp"

int main() {
   rep(n, 0, 2000) assert(miller_rabin(n) == is_prime(n));
   assert(miller_rabin(998244353ULL));
   assert(miller_rabin(1000000007ULL));
   assert(miller_rabin(1000000000000000003ULL));
   assert(!miller_rabin(561ULL));                    // Carmichael number
   assert(!miller_rabin(1000000007ULL * 998244353ULL));
   return 0;
}
