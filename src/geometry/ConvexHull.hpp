// 凸包 (Andrew 法)・凸多角形の直径・切断 (要 0Base.hpp)
bool cmpXY(const Point& a, const Point& b) { return fabs(a.x - b.x) > EPS ? a.x < b.x : a.y < b.y; }
V<Point> convexHull(V<Point> p, bool strict = true) {
   sort(p.begin(), p.end(), cmpXY);
   auto eq = [](Point a, Point b) { return abs(a - b) < EPS; };
   p.erase(unique(p.begin(), p.end(), eq), p.end());
   int n = sz(p), k = 0;
   if(n <= 2) return p;
   V<Point> ch(2 * n);
   auto bad = [&](Point q) {
      ld c = cross(ch[k - 1] - ch[k - 2], q - ch[k - 1]);
      return strict ? c < EPS : c < -EPS;
   };
   rep(i, 0, n) {
      while(k > 1 && bad(p[i])) k--;
      ch[k++] = p[i];
   }
   for(int i = n - 2, t = k; i >= 0; i--) {
      while(k > t && bad(p[i])) k--;
      ch[k++] = p[i];
   }
   ch.resize(k - 1);
   return ch;
}
ld convexDiameter(const V<Point>& poly) {
   int n = sz(poly);
   if(n < 2) return 0;
   if(n == 2) return abs(poly[0] - poly[1]);
   int i = 0, j = 0;
   rep(k, 1, n) {
      if(cmpXY(poly[k], poly[i])) i = k;
      if(cmpXY(poly[j], poly[k])) j = k;
   }
   auto e = [&](int k) { return poly[(k + 1) % n] - poly[k]; };
   ld res = 0;
   int si = i, sj = j;
   do {
      chmax(res, abs(poly[i] - poly[j]));
      if(cross(e(i), e(j)) < 0) i = (i + 1) % n;
      else j = (j + 1) % n;
   } while(i != si || j != sj);
   return res;
}
V<Point> convexCut(const V<Point>& poly, Point p1, Point p2) {
   V<Point> res;
   int n = sz(poly);
   Point v = p2 - p1;
   rep(i, 0, n) {
      Point a = poly[i], b = poly[(i + 1) % n];
      ld c1 = cross(v, a - p1), c2 = cross(v, b - p1);
      if(c1 > -EPS) res.push_back(a);
      if(c1 * c2 < -EPS) res.push_back(a + (b - a) * (c1 / (c1 - c2)));
   }
   return res;
}
