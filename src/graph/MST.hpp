// 最小全域木 (Kruskal 法, 要 UnionFind.hpp): O(E log E)
// edges = {{u, v, cost}, ...}。返り値: {最小コスト和, 採用した辺のインデックス列}
// 非連結なら最小全域森を返す (連結判定は sz(used) == n - 1)
pair<ll, V<int>> kruskal(int n, const V<tuple<int, int, ll>>& edges) {
   int m = sz(edges);
   V<int> ord(m), used;
   iota(ord.begin(), ord.end(), 0);
   sort(ord.begin(), ord.end(), [&](int a, int b) { return get<2>(edges[a]) < get<2>(edges[b]); });
   UnionFind uf(n);
   ll total = 0;
   each(i, ord) {
      auto [u, v, w] = edges[i];
      if(uf.merge(u, v)) total += w, used.push_back(i);
   }
   return {total, used};
}
