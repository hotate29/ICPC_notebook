// 最小費用流 (Primal-Dual, ACL 互換 {flow, cost} 返却, 負コスト辺対応)
struct MinCostFlow {
   struct Edge {
      int to;
      ll cap, cost;
      int rev;
   };
   int n;
   V<V<Edge>> g;
   V<ll> h, dist;
   V<int> pv, pe;
   MinCostFlow(int n_) : n(n_), g(n_), h(n_), dist(n_), pv(n_), pe(n_) {}
   void add_edge(int from, int to, ll cap, ll cost) {
      int r1 = sz(g[to]), r2 = sz(g[from]);
      if(from == to) r1++;
      g[from].push_back({to, cap, cost, r1});
      g[to].push_back({from, 0, -cost, r2});
   }
   // s -> t へ最大 limit 流したときの {流量, 最小費用}
   // 初期グラフに負コスト辺がある場合 has_neg = true (負閉路なし前提)
   pair<ll, ll> flow(int s, int t, ll limit = INF, bool has_neg = false) {
      ll fl = 0, cost = 0;
      fill(h.begin(), h.end(), 0);
      if(has_neg) {  // Bellman-Ford で初期ポテンシャルを計算
         fill(h.begin(), h.end(), INF);
         h[s] = 0;
         bool upd = true;
         for(int it = 0; it < n && upd; it++) {
            upd = false;
            rep(v, 0, n) if(h[v] < INF) each(e, g[v]) if(e.cap > 0 && chmin(h[e.to], h[v] + e.cost)) upd = true;
         }
      }
      while(fl < limit) {
         priority_queue<pair<ll, int>, V<pair<ll, int>>, greater<>> pq;
         fill(dist.begin(), dist.end(), INF);
         dist[s] = 0, pq.push({0, s});
         while(!pq.empty()) {
            auto [d, v] = pq.top();
            pq.pop();
            if(dist[v] < d) continue;
            rep(i, 0, sz(g[v])) {
               auto& e = g[v][i];
               if(e.cap > 0 && chmin(dist[e.to], d + e.cost + h[v] - h[e.to]))
                  pv[e.to] = v, pe[e.to] = i, pq.push({dist[e.to], e.to});
            }
         }
         if(dist[t] == INF) break;
         rep(v, 0, n) if(dist[v] < INF) h[v] += dist[v];
         ll d = limit - fl;
         for(int v = t; v != s; v = pv[v]) chmin(d, g[pv[v]][pe[v]].cap);
         fl += d, cost += d * h[t];
         for(int v = t; v != s; v = pv[v]) {
            auto& e = g[pv[v]][pe[v]];
            e.cap -= d, g[v][e.rev].cap += d;
         }
      }
      return {fl, cost};
   }
};
