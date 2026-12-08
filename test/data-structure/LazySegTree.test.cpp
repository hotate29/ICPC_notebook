// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/data-structure/LazySegTree.hpp"

struct S {
   ll s, len;
};
struct F {
   ll a, b;
};
S op(S l, S r) { return {l.s + r.s, l.len + r.len}; }
S e() { return {0, 0}; }
S mp(F f, S x) { return {f.a * x.s + f.b * x.len, x.len}; }
F comp(F f, F g) { return {f.a * g.a, f.a * g.b + f.b}; }
F id() { return {1, 0}; }

int main() {
   mt19937_64 rnd(2);
   for(int n : {1, 3, 6, 13, 19}) {
      V<ll> a(n);
      V<S> init(n);
      rep(i, 0, n) a[i] = rnd() % 5, init[i] = {a[i], 1};
      LazySegTree<S, op, e, F, mp, comp, id> st(init);
      rep(it, 0, 200) {
         int l = rnd() % (n + 1), r = rnd() % (n + 1);
         if(l > r) swap(l, r);
         F f = {ll(rnd() % 3), ll(rnd() % 4)};
         st.apply(l, r, f);
         rep(i, l, r) a[i] = f.a * a[i] + f.b;
         int p = rnd() % n;
         assert(st.get(p).s == a[p] && st[p].s == a[p]);
         ll sum = 0;
         rep(i, l, r) sum += a[i];
         assert(st.prod(l, r).s == sum);
         ll lim = rnd() % 50;
         int mr = l;
         ll cur = 0;
         while(mr < n && cur + a[mr] <= lim) cur += a[mr++];
         assert(st.max_right(l, [&](S x) { return x.s <= lim; }) == mr);
         int ml = r;
         cur = 0;
         while(ml > 0 && cur + a[ml - 1] <= lim) cur += a[--ml];
         assert(st.min_left(r, [&](S x) { return x.s <= lim; }) == ml);
         assert(st.max_right(l, [](S) { return true; }) == n);
      }
   }
   return 0;
}
