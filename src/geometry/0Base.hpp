// 2次元幾何の共通土台 (long double 統一)
using ld = long double;
const ld EPS = 1e-10, PI = acosl(-1);
struct Point {
   ld x, y;
   Point operator+(Point p) const { return {x + p.x, y + p.y}; }
   Point operator-(Point p) const { return {x - p.x, y - p.y}; }
   Point operator*(ld k) const { return {x * k, y * k}; }
   Point operator/(ld k) const { return {x / k, y / k}; }
};
struct Circle {
   Point c;
   ld r;
};
ld dot(Point a, Point b) { return a.x * b.x + a.y * b.y; }
ld cross(Point a, Point b) { return a.x * b.y - a.y * b.x; }
ld norm(Point a) { return dot(a, a); }
ld abs(Point a) { return sqrtl(norm(a)); }  // 実数絶対値は fabs を使う
Point rot90(Point a) { return {-a.y, a.x}; }
Point rot(Point a, ld rad) {
   ld c = cosl(rad), s = sinl(rad);
   return {a.x * c - a.y * s, a.x * s + a.y * c};
}
Point project(Point p1, Point p2, Point p) {
   Point v = p2 - p1;
   return p1 + v * (dot(p - p1, v) / norm(v));
}
Point reflect(Point p1, Point p2, Point p) { return p + (project(p1, p2, p) - p) * 2; }
// 1:反時計回り -1:時計回り 0:線分上 2:p2-p0-p1 -2:p0-p1-p2
int ccw(Point p0, Point p1, Point p2) {
   Point a = p1 - p0, b = p2 - p0;
   if(cross(a, b) > EPS) return 1;
   if(cross(a, b) < -EPS) return -1;
   if(dot(a, b) < -EPS) return 2;
   if(norm(a) + EPS < norm(b)) return -2;
   return 0;
}
