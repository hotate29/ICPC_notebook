// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/geometry/0Base.hpp"
#include "src/geometry/ClosestPair.hpp"

int main() {
   mt19937_64 rnd(24);
   V<Point> pts(60);
   rep(i, 0, 60) pts[i] = {ld(ll(rnd() % 2000) - 1000) / 10, ld(ll(rnd() % 2000) - 1000) / 10};
   ld brute = INF;
   rep(i, 0, 60) rep(j, i + 1, 60) chmin(brute, abs(pts[i] - pts[j]));
   assert(fabs(closestPair(pts) - brute) < 1e-9);
   return 0;
}
