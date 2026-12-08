// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/data-structure/SparseTable.hpp"

ll st_min(ll a, ll b) { return min(a, b); }

int main() {
   mt19937_64 rnd(3);
   int n = 60;
   V<ll> a(n);
   rep(i, 0, n) a[i] = ll(rnd() % 1000) - 500;
   SparseTable<ll, st_min> st(a);
   rep(l, 0, n) rep(r, l + 1, n + 1) {
      ll mn = INF;
      rep(k, l, r) chmin(mn, a[k]);
      assert(st.prod(l, r) == mn);
   }
   return 0;
}
