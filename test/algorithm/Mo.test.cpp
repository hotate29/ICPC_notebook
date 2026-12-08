// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/algorithm/Mo.hpp"

int main() {
   mt19937_64 rnd(12);
   int n = 120, q = 300;
   V<int> a(n);
   rep(i, 0, n) a[i] = rnd() % 25;
   Mo mo(n);
   V<pair<int, int>> qs(q);
   rep(i, 0, q) {
      int l = rnd() % (n + 1), r = rnd() % (n + 1);
      if(l > r) swap(l, r);
      qs[i] = {l, r};
      mo.add_query(l, r);
   }
   V<int> cnt(25), ans(q);
   int distinct = 0;
   auto add = [&](int i) {
      if(cnt[a[i]]++ == 0) distinct++;
   };
   auto del = [&](int i) {
      if(--cnt[a[i]] == 0) distinct--;
   };
   mo.run(add, del, [&](int id) { ans[id] = distinct; });

   rep(i, 0, q) {
      set<int> s(a.begin() + qs[i].first, a.begin() + qs[i].second);
      assert(ans[i] == sz(s));
   }
   return 0;
}
