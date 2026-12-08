// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/math/IsPrime.hpp"
#include "src/math/Divisors.hpp"
#include "src/math/Factorize.hpp"
#include "src/math/Sieve.hpp"

int main() {
   Sieve sv(1000);
   rep(x, 0, 1001) assert(sv.is_prime(x) == is_prime(x));
   assert((divisors(12) == V<ll>{1, 2, 3, 4, 6, 12}));
   assert((divisors(1) == V<ll>{1}));
   rep(x, 2, 500) {
      auto f1 = factorize(x);
      auto f2 = sv.factor(x);
      assert(sz(f1) == sz(f2));
      ll prod = 1;
      rep(i, 0, sz(f1)) {
         assert(f1[i].first == f2[i].first && f1[i].second == f2[i].second);
         rep(k, 0, f1[i].second) prod *= f1[i].first;
      }
      assert(prod == x);
   }
   return 0;
}
