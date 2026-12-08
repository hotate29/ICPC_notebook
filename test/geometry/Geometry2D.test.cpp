// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/geometry/0Base.hpp"
#include "src/geometry/Line.hpp"
#include "src/geometry/Circle.hpp"
#include "src/geometry/Polygon.hpp"
#include "src/geometry/ConvexHull.hpp"
#include "src/geometry/ArgumentSort.hpp"

int main() {
   Point p = lineIntersection({0, 0}, {2, 2}, {0, 2}, {2, 0});
   assert(abs(p - Point{1, 1}) < 1e-9);
   assert(sz(crossCL({{0, 0}, 5}, {-10, 3}, {10, 3})) == 2);
   assert(sz(crossCL({{0, 0}, 5}, {-10, 5}, {10, 5})) == 1);
   assert(sz(crossCC({{0, 0}, 5}, {{6, 0}, 5})) == 2);
   assert(sz(tangentCP({{0, 0}, 1}, {2, 0})) == 2);
   assert(sz(tangentCC({{0, 0}, 2}, {{6, 0}, 1})) == 4);
   assert(sz(tangentCC({{0, 0}, 2}, {{3, 0}, 1})) == 3);
   assert(sz(tangentCC({{0, 0}, 3}, {{2, 0}, 2})) == 2);
   assert(sz(tangentCC({{0, 0}, 3}, {{1, 0}, 2})) == 1);
   assert(sz(tangentCC({{0, 0}, 5}, {{1, 0}, 1})) == 0);

   V<Point> sq = {{0, 0}, {2, 0}, {2, 2}, {0, 2}, {1, 1}, {1, 0}, {0, 0}};
   auto ch = convexHull(sq);
   assert(sz(ch) == 4 && fabs(polygonArea(ch) - 4) < 1e-9);
   assert(contains(ch, {1, 1}) == 2 && contains(ch, {0, 1}) == 1 && contains(ch, {3, 1}) == 0);
   assert(fabs(convexDiameter(ch) - sqrtl(8)) < 1e-9);
   assert(fabs(polygonArea(convexCut(ch, {1, 0}, {1, 2})) - 2) < 1e-9);

   V<PointL> ps = {{0, -1}, {-1, 0}, {1, 0}, {0, 1}, {0, 0}, {1, 1}, {-1, -1}};
   argumentSort(ps);
   assert(ps[0].x == 0 && ps[0].y == 0 && ps[1].x == 1 && ps[1].y == 0 && ps[6].x == 0 && ps[6].y == -1);
   return 0;
}
