struct UnionFind {
   vector<int> d;
   UnionFind(int n = 0) : d(n, -1) {}
   int find(int x) { return d[x] < 0 ? x : d[x] = find(d[x]); }
   bool same(int a, int b) { return find(a) == find(b); }
   int size(int x) { return -d[find(x)]; }
   bool merge(int a, int b) {
      a = find(a), b = find(b);
      if(a == b) return false;
      if(d[a] > d[b]) swap(a, b);
      d[a] += d[b], d[b] = a;
      return true;
   }
   vector<vector<int>> groups() {
      int n = d.size();
      vector<vector<int>> g(n), res;
      for(int i = 0; i < n; i++) g[find(i)].push_back(i);
      for(auto& v : g)
         if(!v.empty()) res.push_back(move(v));
      return res;
   }
};
