// スライド最小値 (単調デック): 長さ w の各区間 [i, i + w) の最小値 (O(N))
// 最大値にしたい場合は a[deq.back()] >= a[i] を <= に変える
template<class T> V<T> slide_min(const V<T>& a, int w) {
   int n = sz(a);
   V<T> res;
   deque<int> deq;
   rep(i, 0, n) {
      while(!deq.empty() && a[deq.back()] >= a[i]) deq.pop_back();
      deq.push_back(i);
      if(deq.front() <= i - w) deq.pop_front();
      if(i >= w - 1) res.push_back(a[deq.front()]);
   }
   return res;
}
