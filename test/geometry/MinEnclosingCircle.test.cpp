// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/geometry/0Base.hpp"
#include "src/geometry/MinEnclosingCircle.hpp"

int main() {
   V<Point> pts = {{0, 0}, {2, 0}, {1, 2}, {1, 0.5}};
   auto c = minEnclosingCircle(pts);
   each(p, pts) assert(abs(p - c.c) <= c.r + 1e-9);
   assert(fabs(c.r - 1.25) < 1e-9);
   return 0;
}
