// 最近点対の距離 (分割統治, 要 0Base.hpp): O(N log^2 N)
ld closestPairRec(V<Point>& p, int l, int r) {
   if(r - l <= 1) return INF;
   int m = (l + r) / 2;
   ld mx = p[m].x, d = min(closestPairRec(p, l, m), closestPairRec(p, m, r));
   V<Point> s;
   rep(i, l, r) if(fabs(p[i].x - mx) < d) s.push_back(p[i]);
   sort(s.begin(), s.end(), [](Point a, Point b) { return a.y < b.y; });
   rep(i, 0, sz(s)) for(int j = i + 1; j < sz(s) && s[j].y - s[i].y < d; j++) chmin(d, abs(s[i] - s[j]));
   return d;
}
ld closestPair(V<Point> pts) {
   sort(pts.begin(), pts.end(), [](Point a, Point b) { return fabs(a.x - b.x) > EPS ? a.x < b.x : a.y < b.y; });
   return closestPairRec(pts, 0, sz(pts));
}
