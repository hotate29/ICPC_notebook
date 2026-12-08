// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/algorithm/SlideMin.hpp"

int main() {
   mt19937_64 rnd(23);
   int n = 60;
   V<ll> a(n);
   rep(i, 0, n) a[i] = ll(rnd() % 100) - 50;
   for(int w : {1, 2, 5, 17, 60}) {
      auto got = slide_min(a, w);
      assert(sz(got) == n - w + 1);
      rep(i, 0, n - w + 1) {
         ll mn = INF;
         rep(j, i, i + w) chmin(mn, a[j]);
         assert(got[i] == mn);
      }
   }
   return 0;
}
