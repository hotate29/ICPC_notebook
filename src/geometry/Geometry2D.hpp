// 2次元幾何基本セット (long double 統一)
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

// 射影・反射・CCW (1:反時計 -1:時計 0:線上 2:後 -2:前)
Point project(Point p1, Point p2, Point p) {
   Point v = p2 - p1;
   return p1 + v * (dot(p - p1, v) / norm(v));
}
Point reflect(Point p1, Point p2, Point p) { return p + (project(p1, p2, p) - p) * 2; }
int ccw(Point p0, Point p1, Point p2) {
   Point a = p1 - p0, b = p2 - p0;
   if(cross(a, b) > EPS) return 1;
   if(cross(a, b) < -EPS) return -1;
   if(dot(a, b) < -EPS) return 2;
   if(norm(a) + EPS < norm(b)) return -2;
   return 0;
}

// 線分交差・直線交点・距離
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

// 円と直線・2円の交点・接線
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

// 多角形 (面積・包含 2内/1辺/0外)・凸包 (Andrew 法)・直径・切断
ld polygonArea(const V<Point>& poly) {
   ld s = 0;
   int n = sz(poly);
   rep(i, 0, n) s += cross(poly[i], poly[(i + 1) % n]);
   return fabs(s) / 2;
}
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

// 偏角ソート (整数座標・誤差なし, [0, 2π), 原点は先頭)
struct PointL {
   ll x, y;
   PointL operator+(PointL p) const { return {x + p.x, y + p.y}; }
   PointL operator-(PointL p) const { return {x - p.x, y - p.y}; }
};
ll crossL(PointL a, PointL b) { return a.x * b.y - a.y * b.x; }
int halfL(PointL p) { return (p.x == 0 && p.y == 0) ? 0 : (p.y < 0 || (p.y == 0 && p.x < 0)) ? 2 : 1; }
void argumentSort(V<PointL>& ps) {
   sort(ps.begin(), ps.end(), [](PointL a, PointL b) {
      return halfL(a) != halfL(b) ? halfL(a) < halfL(b) : crossL(a, b) > 0;
   });
}
