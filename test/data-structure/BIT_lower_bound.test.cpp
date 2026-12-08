// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/data-structure/BIT.hpp"

int main() {
   mt19937_64 rnd(5);
   int n = 50;
   BIT bit(n);
   V<ll> a(n, 0);
   rep(it, 0, 300) {
      int p = rnd() % n;
      ll x = rnd() % 10;
      bit.add(p, x), a[p] += x;
      ll tot = bit.sum(n);
      ll w = ll(rnd() % (tot + 6)) - 2;
      ll got = bit.lower_bound(w);
      ll exp = n;
      if(w <= 0) exp = 0;
      else {
         ll acc = 0;
         rep(i, 0, n) {
            acc += a[i];
            if(acc >= w) {
               exp = i;
               break;
            }
         }
      }
      assert(got == exp);
   }
   return 0;
}
