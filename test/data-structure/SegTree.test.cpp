// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/data-structure/SegTree.hpp"

ll seg_op(ll a, ll b) { return a + b; }
ll seg_e() { return 0; }

int main() {
   mt19937_64 rnd(1);
   for(int n : {1, 2, 3, 5, 7, 13, 16, 25}) {
      V<ll> a(n);
      rep(i, 0, n) a[i] = rnd() % 10;
      SegTree<ll, seg_op, seg_e> st(a);
      rep(it, 0, 200) {
         int p = rnd() % n;
         ll x = rnd() % 10;
         a[p] = x, st.set(p, x);
         assert(st.get(p) == x && st[p] == x);
         int l = rnd() % (n + 1), r = rnd() % (n + 1);
         if(l > r) swap(l, r);
         ll sum = 0;
         rep(i, l, r) sum += a[i];
         assert(st.prod(l, r) == sum);
         ll lim = rnd() % 40;
         int mr = l;
         ll cur = 0;
         while(mr < n && cur + a[mr] <= lim) cur += a[mr++];
         assert(st.max_right(l, [&](ll s) { return s <= lim; }) == mr);
         int ml = r;
         cur = 0;
         while(ml > 0 && cur + a[ml - 1] <= lim) cur += a[--ml];
         assert(st.min_left(r, [&](ll s) { return s <= lim; }) == ml);
         assert(st.max_right(l, [](ll) { return true; }) == n);
         assert(st.min_left(r, [](ll) { return true; }) == 0);
      }
   }
   return 0;
}
