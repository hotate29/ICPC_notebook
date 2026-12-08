// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/data-structure/SortedList.hpp"

int main() {
   mt19937_64 rnd(25);
   SortedList<ll> sl;
   multiset<ll> ms;
   rep(it, 0, 500) {
      int op = rnd() % 4;
      if(op <= 1 || ms.empty()) {
         ll x = ll(rnd() % 20) - 10;
         sl.add(x), ms.insert(x);
      } else if(op == 2) {
         ll x = ll(rnd() % 20) - 10;
         bool got = sl.erase_one(x);
         auto p = ms.find(x);
         bool exp = (p != ms.end());
         if(exp) ms.erase(p);
         assert(got == exp);
      } else {
         int k = int(rnd() % sz(ms));
         if(rnd() % 2) k -= sz(ms);  // negative index test
         int pos = k < 0 ? k + sz(ms) : k;
         auto p = next(ms.begin(), pos);
         ll exp = *p;
         ms.erase(p);
         assert(sl.pop(k) == exp);
      }
      assert(sl.size() == sz(ms));
      V<ll> vec(ms.begin(), ms.end());
      rep(i, 0, sz(vec)) {
         assert(sl[i] == vec[i]);
         assert(sl[i - sz(vec)] == vec[i]);
      }
      ll q = ll(rnd() % 24) - 12;
      int lt = lower_bound(vec.begin(), vec.end(), q) - vec.begin();
      int le = upper_bound(vec.begin(), vec.end(), q) - vec.begin();
      assert(sl.count_lt(q) == lt && sl.count_le(q) == le && sl.count(q) == le - lt);
      assert(sl.contains(q) == (le > lt));
   }
   return 0;
}
