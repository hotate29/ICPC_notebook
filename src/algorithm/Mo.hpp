// Mo's Algorithm (オフライン区間クエリ [l, r)): O((N + Q) sqrt(Q))
struct Mo {
   int n;
   V<int> L, R;
   Mo(int n_) : n(n_) {}
   void add_query(int l, int r) { L.push_back(l), R.push_back(r); }
   template<class AL, class AR, class DL, class DR, class REM>
   void run(AL add_l, AR add_r, DL del_l, DR del_r, REM rem) const {
      int q = sz(L);
      if(!q) return;
      int bs = max(1, int(n / max(1.0, sqrt(q))));
      V<int> ord(q);
      iota(ord.begin(), ord.end(), 0);
      sort(ord.begin(), ord.end(), [&](int a, int b) {
         int ba = L[a] / bs, bb = L[b] / bs;
         if(ba != bb) return ba < bb;
         return (ba & 1) ? R[a] > R[b] : R[a] < R[b];
      });
      int l = 0, r = 0;
      each(idx, ord) {
         while(l > L[idx]) add_l(--l);
         while(r < R[idx]) add_r(r++);
         while(l < L[idx]) del_l(l++);
         while(r > R[idx]) del_r(--r);
         rem(idx);
      }
   }
   // 左右対称なときの省略版: add(i), del(i), rem(query_id)
   template<class A, class D, class REM> void run(A add, D del, REM rem) const { run(add, add, del, del, rem); }
};
