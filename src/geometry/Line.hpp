// 線分交差・直線交点・距離 (要 0Base.hpp)
bool intersectSS(Point p0, Point p1, Point p2, Point p3) {
   if(norm(p1 - p0) < EPS) return ccw(p2, p3, p0) == 0;
   if(norm(p3 - p2) < EPS) return ccw(p0, p1, p2) == 0;
   return ccw(p0, p1, p2) * ccw(p0, p1, p3) <= 0 && ccw(p2, p3, p0) * ccw(p2, p3, p1) <= 0;
}
// 2直線 p0p1, p2p3 の交点 (平行でない前提)
Point lineIntersection(Point p0, Point p1, Point p2, Point p3) {
   Point a = p1 - p0, b = p3 - p2;
   return p0 + a * (cross(b, p2 - p0) / cross(b, a));
}
ld distLP(Point a, Point b, Point p) { return fabs(cross(b - a, p - a)) / abs(b - a); }
ld distSP(Point a, Point b, Point p) {
   if(dot(b - a, p - a) <= 0) return abs(p - a);
   if(dot(a - b, p - b) <= 0) return abs(p - b);
   return distLP(a, b, p);
}
ld distSS(Point p0, Point p1, Point p2, Point p3) {
   if(intersectSS(p0, p1, p2, p3)) return 0;
   return min({distSP(p2, p3, p0), distSP(p2, p3, p1), distSP(p0, p1, p2), distSP(p0, p1, p3)});
}
