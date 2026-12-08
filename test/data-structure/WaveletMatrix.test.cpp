// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/data-structure/WaveletMatrix.hpp"

int main() {
   mt19937_64 rnd(10);
   // Test edge sizes including 64 (word boundary) and all zeros
   for(int n : {1, 5, 64, 130}) {
      V<ll> a(n);
      rep(i, 0, n) a[i] = (n == 5) ? 0 : ll(rnd() % 50);
      WaveletMatrix wm(a);
      rep(it, 0, 200) {
         int l = rnd() % n, r = l + 1 + rnd() % (n - l);
         V<ll> sub(a.begin() + l, a.begin() + r);
         sort(sub.begin(), sub.end());
         int k = rnd() % sz(sub);
         assert(wm.kth_smallest(l, r, k) == sub[k]);
         assert(wm.kth_largest(l, r, k) == sub[sz(sub) - 1 - k]);

         ll lo = ll(rnd() % 60) - 5, hi = ll(rnd() % 60) - 5;
         int cnt = 0;
         each(x, sub) if(lo <= x && x < hi) cnt++;
         assert(wm.range_freq(l, r, lo, hi) == cnt);

         ll pv = -1;
         each(x, sub) if(x < hi) chmax(pv, x);
         assert(wm.prev_value(l, r, hi) == pv);

         ll nv = -1;
         each(x, sub) if(x >= lo) {
            nv = x;
            break;
         }
         assert(wm.next_value(l, r, lo) == nv);
      }
   }
   // Large values up to 10^18
   {
      V<ll> a = {0, 1000000000000000000LL, 500000000000000000LL, 123456789012345LL};
      WaveletMatrix wm(a);
      assert(wm.kth_smallest(0, 4, 2) == 500000000000000000LL);
      assert(wm.range_freq(0, 4, 1, 1000000000000000000LL) == 2);
      assert(wm.prev_value(0, 4, 1000000000000000000LL) == 500000000000000000LL);
   }
   return 0;
}
