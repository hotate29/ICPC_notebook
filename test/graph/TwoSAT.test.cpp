// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/graph/SCC.hpp"
#include "src/graph/TwoSAT.hpp"

int main() {
   mt19937_64 rnd(7);
   rep(tc, 0, 100) {
      int n = 1 + rnd() % 10, cm = rnd() % 20;
      TwoSAT ts(n);
      V<tuple<int, bool, int, bool>> cs;
      rep(i, 0, cm) {
         int a = rnd() % n, b = rnd() % n;
         bool fa = rnd() % 2, fb = rnd() % 2;
         ts.add_clause(a, fa, b, fb);
         cs.push_back({a, fa, b, fb});
      }
      bool brute = false;
      rep(mask, 0, 1 << n) {
         bool ok = true;
         for(auto [a, fa, b, fb] : cs)
            if(((mask >> a & 1) != fa) && ((mask >> b & 1) != fb)) ok = false;
         if(ok) {
            brute = true;
            break;
         }
      }
      bool ok = ts.satisfiable();
      assert(ok == brute);
      if(ok) {
         for(auto [a, fa, b, fb] : cs) assert((ts.ans[a] == fa) || (ts.ans[b] == fb));
      }
   }
   return 0;
}
