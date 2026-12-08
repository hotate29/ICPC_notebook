// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/data-structure/WeightedUnionFind.hpp"

int main() {
   mt19937_64 rnd(4);
   int n = 40;
   V<ll> val(n);
   rep(i, 0, n) val[i] = ll(rnd() % 200) - 100;
   WeightedUnionFind<ll> uf(n);
   rep(it, 0, 200) {
      int a = rnd() % n, b = rnd() % n;
      if(uf.same(a, b)) {
         assert(uf.diff(a, b) == val[b] - val[a]);
         assert(uf.merge(a, b, val[b] - val[a]) == true);
         assert(uf.merge(a, b, val[b] - val[a] + 1) == false);
      } else {
         assert(uf.merge(a, b, val[b] - val[a]) == true);
         assert(uf.same(a, b) && uf.diff(a, b) == val[b] - val[a]);
      }
   }
   return 0;
}
