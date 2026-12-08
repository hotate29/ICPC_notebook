// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/data-structure/CumSum2D.hpp"

int main() {
   mt19937_64 rnd(9);
   int h = 12, w = 15;
   V<V<ll>> a(h, V<ll>(w));
   CumSum2D<ll> cs2(h, w);
   rep(i, 0, h) rep(j, 0, w) {
      a[i][j] = ll(rnd() % 200) - 100;
      cs2.add(i, j, a[i][j]);
   }
   cs2.build();
   CumSum2D<ll> cs1(a);
   rep(r1, 0, h + 1) rep(r2, r1, h + 1) rep(c1, 0, w + 1) rep(c2, c1, w + 1) {
      ll brute = 0;
      rep(i, r1, r2) rep(j, c1, c2) brute += a[i][j];
      assert(cs1.sum(r1, c1, r2, c2) == brute);
      assert(cs2.sum(r1, c1, r2, c2) == brute);
   }
   return 0;
}
