// 円と直線・2円の交点・接線 (要 0Base.hpp)
int intersectCC(Circle c1, Circle c2) {  // 共通接線数: 4離 3外接 2交 1内接 0内包
   ld d = abs(c1.c - c2.c), s = c1.r + c2.r, t = fabs(c1.r - c2.r);
   if(d > s + EPS) return 4;
   if(d > s - EPS) return 3;
   if(d > t + EPS) return 2;
   if(d > t - EPS) return 1;
   return 0;
}
V<Point> crossCL(Circle c, Point p1, Point p2) {
   Point h = project(p1, p2, c.c);
   ld d2 = norm(h - c.c), r2 = c.r * c.r;
   if(d2 > r2 + EPS) return {};
   ld t = sqrtl(max(ld(0), r2 - d2));
   Point e = (p2 - p1) / abs(p2 - p1);
   if(t < EPS) return {h};
   return {h - e * t, h + e * t};
}
V<Point> crossCC(Circle c1, Circle c2) {
   ld d = abs(c1.c - c2.c);
   if(d < EPS || d > c1.r + c2.r + EPS || d < fabs(c1.r - c2.r) - EPS) return {};
   ld x = (d * d + c1.r * c1.r - c2.r * c2.r) / (2 * d);
   ld y = sqrtl(max(ld(0), c1.r * c1.r - x * x));
   Point e = (c2.c - c1.c) / d, n = rot90(e);
   if(y < EPS) return {c1.c + e * x};
   return {c1.c + e * x + n * y, c1.c + e * x - n * y};
}
V<Point> tangentCP(Circle c, Point p) {
   ld d2 = norm(p - c.c), r2 = c.r * c.r;
   if(d2 < r2 - EPS) return {};
   ld h = sqrtl(max(ld(0), d2 - r2));
   Point v = (p - c.c) * (r2 / d2), w = rot90(p - c.c) * (c.r * h / d2);
   if(h < EPS) return {c.c + v};
   return {c.c + v + w, c.c + v - w};
}
V<pair<Point, Point>> tangentCC(Circle c1, Circle c2) {
   V<pair<Point, Point>> res;
   Point d = c2.c - c1.c;
   ld dist = abs(d);
   if(dist < EPS) return res;
   Point e = d / dist;
   for(int s : {-1, 1}) {
      ld dr = c1.r - s * c2.r;
      if(dist < fabs(dr) - EPS) continue;
      ld c = dr / dist, h = sqrtl(max(ld(0), ld(1) - c * c));
      for(int t : {-1, 1}) {
         Point n = e * c + rot90(e) * (t * h);
         Point p1 = c1.c + n * c1.r;
         Point p2 = h < EPS ? p1 + rot90(n) : c2.c + n * (s * c2.r);
         res.push_back({p1, p2});
         if(h < EPS) break;
      }
   }
   return res;
}
