// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/algorithm/Doubling.hpp"

int main() {
   mt19937_64 rnd(22);
   int n = 25;
   V<int> to(n);
   V<ll> w(n);
   rep(i, 0, n) to[i] = (rnd() % 8 == 0) ? -1 : int(rnd() % n), w[i] = ll(rnd() % 50) - 20;
   Doubling<ll> db(to, w, 100);
   rep(s, 0, n) rep(k, 0, 40) {
      int cur = s;
      ll sum = 0;
      rep(step, 0, k) {
         if(cur == -1) break;
         sum += w[cur], cur = to[cur];
      }
      auto [got_v, got_s] = db.query(s, k);
      assert(got_v == cur && got_s == sum);
   }
   return 0;
}
