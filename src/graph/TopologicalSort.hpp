// トポロジカルソート (Kahn 法): O(V + E)
// 閉路があれば返り値のサイズ < n。辞書順最小にしたい場合は queue を
// priority_queue<int, V<int>, greater<>> に変える
V<int> topological_sort(const V<V<int>>& g) {
   int n = sz(g);
   V<int> deg(n), res;
   rep(u, 0, n) each(v, g[u]) deg[v]++;
   queue<int> q;
   rep(i, 0, n) if(deg[i] == 0) q.push(i);
   while(!q.empty()) {
      int u = q.front();
      q.pop();
      res.push_back(u);
      each(v, g[u]) if(--deg[v] == 0) q.push(v);
   }
   return res;
}
