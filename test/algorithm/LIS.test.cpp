// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/algorithm/LIS.hpp"

int main() {
   V<ll> a = {3, 1, 2, 2, 4, 3, 5};
   auto s = lis(a, true);
   assert(sz(s) == 4);
   rep(i, 1, sz(s)) assert(s[i - 1] < s[i] && a[s[i - 1]] < a[s[i]]);
   auto w = lis(a, false);
   assert(sz(w) == 5);
   rep(i, 1, sz(w)) assert(w[i - 1] < w[i] && a[w[i - 1]] <= a[w[i]]);
   assert(lis(V<ll>{}).empty());
   return 0;
}
