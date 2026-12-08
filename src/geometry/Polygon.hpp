// 多角形の面積・点包含判定 (要 0Base.hpp)
ld polygonArea(const V<Point>& poly) {
   ld s = 0;
   int n = sz(poly);
   rep(i, 0, n) s += cross(poly[i], poly[(i + 1) % n]);
   return fabs(s) / 2;
}
// 内部: 2, 辺上: 1, 外部: 0
int contains(const V<Point>& poly, Point p) {
   bool in = false;
   int n = sz(poly);
   rep(i, 0, n) {
      Point a = poly[i] - p, b = poly[(i + 1) % n] - p;
      if(fabs(cross(a, b)) < EPS && dot(a, b) < EPS) return 1;
      if(a.y > b.y) swap(a, b);
      if(a.y <= 0 && 0 < b.y && cross(a, b) > 0) in = !in;
   }
   return in ? 2 : 0;
}
