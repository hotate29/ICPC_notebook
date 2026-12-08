// 外接円 & 最小包含円 (Welzl 法, 要 0Base.hpp): 期待 O(N), 再帰なし
Circle circle2(Point a, Point b) { return {(a + b) / 2, abs(a - b) / 2}; }
Circle circumcircle(Point a, Point b, Point c) {
   Point ab = b - a, ac = c - a;
   ld d = 2 * cross(ab, ac);
   if(fabs(d) < EPS) {
      ld d1 = abs(a - b), d2 = abs(b - c), d3 = abs(c - a);
      if(d1 >= d2 && d1 >= d3) return circle2(a, b);
      return d2 >= d3 ? circle2(b, c) : circle2(c, a);
   }
   Point o = Point{ac.y * norm(ab) - ab.y * norm(ac), ab.x * norm(ac) - ac.x * norm(ab)} / d + a;
   return {o, abs(o - a)};
}
Circle minEnclosingCircle(V<Point> p) {
   if(p.empty()) return {{0, 0}, 0};
   shuffle(p.begin(), p.end(), mt19937(random_device{}()));
   auto in = [](Circle c, Point q) { return abs(c.c - q) <= c.r + EPS; };
   Circle c = {p[0], 0};
   rep(i, 1, sz(p)) {
      if(in(c, p[i])) continue;
      c = {p[i], 0};
      rep(j, 0, i) {
         if(in(c, p[j])) continue;
         c = circle2(p[i], p[j]);
         rep(k, 0, j) if(!in(c, p[k])) c = circumcircle(p[i], p[j], p[k]);
      }
   }
   return c;
}
