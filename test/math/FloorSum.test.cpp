// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/math/FloorSum.hpp"

int main() {
   auto floor_div = [](ll x, ll m) { return x >= 0 ? x / m : (x - m + 1) / m; };
   rep(n, 0, 12) rep(m, 1, 10) rep(a, -10, 12) rep(b, -10, 12) {
      ll brute = 0;
      rep(i, 0, n) brute += floor_div(a * i + b, m);
      assert(floor_sum(n, m, a, b) == brute);
   }
   return 0;
}
