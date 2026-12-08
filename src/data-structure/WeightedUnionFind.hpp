// 重み付き Union-Find (ポテンシャル付き): weight(b) - weight(a) = w を管理
template<class T = ll> struct WeightedUnionFind {
   V<int> d;
   V<T> ws;
   WeightedUnionFind(int n = 0) : d(n, -1), ws(n, 0) {}
   int find(int x) {
      if(d[x] < 0) return x;
      int r = find(d[x]);
      ws[x] += ws[d[x]];
      return d[x] = r;
   }
   T weight(int x) { return find(x), ws[x]; }
   T diff(int a, int b) { return weight(b) - weight(a); }  // same(a, b) 前提
   bool same(int a, int b) { return find(a) == find(b); }
   int size(int x) { return -d[find(x)]; }
   // weight(b) - weight(a) = w となるよう併合。矛盾があれば false
   bool merge(int a, int b, T w) {
      w += weight(a) - weight(b);
      a = find(a), b = find(b);
      if(a == b) return w == 0;
      if(d[a] > d[b]) swap(a, b), w = -w;
      d[a] += d[b], d[b] = a, ws[b] = w;
      return true;
   }
};
