// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/math/MillerRabin.hpp"
#include "src/math/PollardRho.hpp"

int main() {
   for(uint64_t x : {1ULL, 2ULL, 12ULL, 360ULL, 998244353ULL, 1000000007ULL * 998244353ULL,
                     1000000000000000000ULL, 1000000000000000003ULL}) {
      auto fs = pollard_factor(x);
      uint64_t prod = 1;
      rep(i, 0, sz(fs)) {
         assert(miller_rabin(fs[i]));
         if(i > 0) assert(fs[i - 1] <= fs[i]);
         prod *= fs[i];
      }
      assert(prod == x);
   }
   return 0;
}
