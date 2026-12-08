#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
// 重複あり順序統計木 (Python の SortedList 相当): 各操作 O(log N)
// pbds の less_equal 罠を避けるため内部で (値, 連番ID) を管理
template<class T = ll> struct SortedList {
   __gnu_pbds::tree<pair<T, int>,
                    __gnu_pbds::null_type,
                    less<pair<T, int>>,
                    __gnu_pbds::rb_tree_tag,
                    __gnu_pbds::tree_order_statistics_node_update>
       st;
   int uid = 0;
   int size() const { return sz(st); }
   bool empty() const { return st.empty(); }
   void add(const T& x) { st.insert({x, uid++}); }
   bool erase_one(const T& x) {
      auto it = st.lower_bound({x, -1});
      if(it == st.end() || it->first != x) return false;
      st.erase(it);
      return true;
   }
   int count_lt(const T& x) const { return st.order_of_key({x, -1}); }       // x 未満の個数 (bisect_left)
   int count_le(const T& x) const { return st.order_of_key({x, INT_MAX}); }  // x 以下の個数 (bisect_right)
   int count(const T& x) const { return count_le(x) - count_lt(x); }
   bool contains(const T& x) const { return count(x) > 0; }
   // k 番目に小さい値 (0-indexed, 負添字対応: -1 で最大値)
   T operator[](int k) const {
      if(k < 0) k += size();
      return st.find_by_order(k)->first;
   }
   // k 番目を削除して返す (デフォルト -1: 最大値, 0: 最小値)
   T pop(int k = -1) {
      if(k < 0) k += size();
      auto it = st.find_by_order(k);
      T res = it->first;
      st.erase(it);
      return res;
   }
};
