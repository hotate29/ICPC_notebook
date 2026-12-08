// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/math/ExtGCD.hpp"
#include "src/math/CRT.hpp"

int main() {
   {
      auto [r, m] = crt({2, 3, 2}, {3, 5, 7});
      assert(r == 23 && m == 105);
   }
   {
      auto [r, m] = crt({1, 2}, {4, 6});
      assert(r == 0 && m == 0);
   }
   // Large moduli (~10^9 * ~10^9) overflow check
   {
      V<ll> R = {123456789, 987654321}, M = {1000000007, 998244353};
      auto [r, m] = crt(R, M);
      assert(m == 1000000007LL * 998244353LL);
      assert(r % M[0] == R[0] && r % M[1] == R[1]);
   }
   return 0;
}
