// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/graph/tree/Rerooting.hpp"

int main() {
   // Verify max distance from every node on random weighted tree
   mt19937_64 rnd(21);
   int n = 40;
   Rerooting<ll, ll> rr(n);
   V<V<pair<int, ll>>> g(n);
   rep(i, 1, n) {
      int p = rnd() % i;
      ll w = 1 + rnd() % 50;
      rr.add_edge(p, i, w);
      g[p].push_back({i, w}), g[i].push_back({p, w});
   }
   auto ans = rr.solve(
      [](ll a, ll b) { return max(a, b); },
      []() { return 0LL; },
      [](ll val, ll w, int) { return val + w; },
      [](ll val, int) { return val; });
   rep(s, 0, n) {
      V<ll> d(n, -1);
      queue<int> q;
      d[s] = 0, q.push(s);
      ll mx = 0;
      while(!q.empty()) {
         int u = q.front();
         q.pop();
         chmax(mx, d[u]);
         for(auto [v, w] : g[u])
            if(d[v] == -1) d[v] = d[u] + w, q.push(v);
      }
      assert(ans[s] == mx);
   }
   return 0;
}
