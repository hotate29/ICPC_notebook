// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/modint/modint.hpp"
#include "src/math/GaussJordan.hpp"
#include "src/math/XorBasis.hpp"
#include "src/math/GaussF2.hpp"

int main() {
   {
      V<V<double>> A = {{2, 1, -1}, {-3, -1, 2}, {-2, 1, 2}};
      V<double> b = {8, -11, -3};
      auto x = linear_eq(A, b);
      assert(sz(x) == 3 && fabs(x[0] - 2) < 1e-7 && fabs(x[1] - 3) < 1e-7 && fabs(x[2] + 1) < 1e-7);
   }
   {
      V<V<mm>> A = {{2, 1}, {1, 3}};
      V<mm> b = {5, 5};
      auto x = linear_eq(A, b);
      assert(sz(x) == 2 && x[0].x == 2 && x[1].x == 1);
   }
   {
      mt19937_64 rnd(8);
      rep(tc, 0, 50) {
         int n = 1 + rnd() % 9;
         V<ll> vals(n);
         XorBasis xb;
         rep(i, 0, n) vals[i] = rnd() % 1024, xb.add(vals[i]);
         ll init = rnd() % 1024, brute = init;
         rep(mask, 0, 1 << n) {
            ll cur = init;
            rep(i, 0, n) if(mask >> i & 1) cur ^= vals[i];
            chmax(brute, cur);
         }
         assert(xb.max_xor(init) == brute);
      }
   }
   {
      V<bitset<8>> a(3);
      a[0][0] = 1, a[0][1] = 1, a[0][3] = 1;
      a[1][1] = 1, a[1][2] = 1, a[1][3] = 0;
      a[2][0] = 1, a[2][2] = 1, a[2][3] = 1;
      int rk = gauss_f2<8>(a, 4, true);
      assert(rk == 2 && a[2][3] == 0);
   }
   return 0;
}
