// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/graph/tree/HLD.hpp"
#include "src/data-structure/BIT.hpp"

int main() {
   mt19937_64 rnd(11);
   int n = 45;
   HLD hld(n);
   V<int> p(n, -1);
   V<ll> vw(n), ew(n);
   rep(i, 1, n) {
      p[i] = rnd() % i;
      hld.add_edge(p[i], i);
      ew[i] = rnd() % 100;
   }
   rep(i, 0, n) vw[i] = rnd() % 100;
   hld.build(0);

   BIT vbit(n), ebit(n);
   rep(i, 0, n) vbit.add(hld.in[i], vw[i]);
   rep(i, 1, n) ebit.add(hld.in[i], ew[i]);

   rep(u, 0, n) rep(v, 0, n) {
      // Brute force path
      int a = u, b = v;
      ll exp_v = 0, exp_e = 0;
      int len = 0;
      while(a != b) {
         if(hld.dep[a] < hld.dep[b]) swap(a, b);
         exp_v += vw[a], exp_e += ew[a], a = p[a], len++;
      }
      exp_v += vw[a];
      assert(hld.lca(u, v) == a && hld.dist(u, v) == len);

      ll got_v = 0, got_e = 0;
      hld.path(u, v, false, [&](int l, int r) { got_v += vbit.sum(l, r); });
      hld.path(u, v, true, [&](int l, int r) { got_e += ebit.sum(l, r); });
      assert(got_v == exp_v && got_e == exp_e);
   }

   // Subtree sum check
   rep(r, 0, n) {
      ll brute = 0;
      rep(x, 0, n) {
         int cur = x;
         while(cur != -1 && cur != r) cur = p[cur];
         if(cur == r) brute += vw[x];
      }
      auto [l, ri] = hld.subtree(r);
      assert(vbit.sum(l, ri) == brute);
   }
   return 0;
}
