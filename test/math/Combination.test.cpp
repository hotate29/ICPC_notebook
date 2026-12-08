// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/modint/modint.hpp"
#include "src/math/Combination.hpp"

int main() {
   Comb<mm> comb(100);
   assert(comb.C(10, 3).x == 120);
   assert(comb.P(10, 3).x == 720);
   assert(comb.H(3, 4).x == 15);
   assert(comb.H(0, 0).x == 1);
   assert(comb.C(5, 6).x == 0);
   // Pascal's triangle check
   rep(n, 1, 30) rep(r, 1, n) assert(comb.C(n, r).x == (comb.C(n - 1, r - 1) + comb.C(n - 1, r)).x);
   return 0;
}
