// 流量上下限制約付きフロー (要 Dinic.hpp)
struct LowerBoundFlow {
   int n, S, T;
   Dinic mf;
   V<ll> bal;
   ll need = 0;
   LowerBoundFlow(int n_) : n(n_), S(n_), T(n_ + 1), mf(n_ + 2), bal(n_) {}
   void add(int u, int v, ll low, ll high) {
      mf.add(u, v, high - low);
      bal[u] -= low, bal[v] += low;
   }
   bool build_and_check() {
      rep(i, 0, n) {
         if(bal[i] > 0) mf.add(S, i, bal[i]), need += bal[i];
         else if(bal[i] < 0) mf.add(i, T, -bal[i]);
      }
      return mf.flow(S, T) == need;
   }
   // s -> t の制約を満たす最大流 (存在しなければ -1)。呼べるのは 1 回のみ
   ll max_flow(int s, int t) {
      ll eid = mf.add(t, s, INF);
      if(!build_and_check()) return -1;
      auto& e = mf.g[t][eid];
      auto& re = mf.g[s][e.rev];
      ll f0 = re.c;
      e.c = re.c = 0;
      return f0 + mf.flow(s, t);
   }
   // s -> t の制約を満たす最小流 (存在しなければ -1)。呼べるのは 1 回のみ
   ll min_flow(int s, int t) {
      ll eid = mf.add(t, s, INF);
      if(!build_and_check()) return -1;
      auto& e = mf.g[t][eid];
      auto& re = mf.g[s][e.rev];
      ll f0 = re.c;
      e.c = re.c = 0;
      return f0 - mf.flow(t, s);
   }
};
