#### PBDS (`__gnu_pbds`) できること早見表

##### 1. 順序統計木 `TreeSet`（`pbds.hpp` / 重複ありは `SortedList.hpp`）

| 操作 | 計算量 | 内容 |
| --- | --- | --- |
| `insert(x)` / `erase(x)` / `find(x)` | $O(\log N)$ | `std::set` / `std::map` と同じ（`T = null_type` で set） |
| `lower_bound(x)` / `upper_bound(x)` | $O(\log N)$ | `x` 以上 / `x` より大きい最小要素のイテレータ |
| `find_by_order(k)` | $O(\log N)$ | 小さい方から $k$ 番目 (0-indexed) のイテレータ（範囲外は `end()`） |
| `order_of_key(x)` | $O(\log N)$ | `x` より真に小さい要素の個数 |
| `a.join(b)` | $O(\log N)$ | 2 木を破壊的マージ（`b` は空。※キー範囲が重なると例外） |
| `a.split(x, b)` | $O(\log N)$ | `x` より大きい要素を `b` へ移動（`a` に `x` 以下が残る） |

- **`count(x)` は無い**（存在判定は `find(x) != end()`）
- **`less_equal<K>` は `erase`・`lower_bound` が壊れる**ため重複ありは `SortedList.hpp` を使う

##### 2. 高速ハッシュ `HashSet`（`gp_hash_table`）

- `std::unordered_set` / `unordered_map` より 2〜5 倍高速、カスタムハッシュ `H` で衝突ハック回避
- `operator[]`, `find`, `insert`, `erase`, `resize` が使える（こちらも `count(x)` は無し）

##### 3. マージ可能・値変更可能ヒープ `__gnu_pbds::priority_queue`

```cpp
#include <ext/pb_ds/priority_queue.hpp>
template<class T> using MergeHeap =
    __gnu_pbds::priority_queue<T, greater<T>, __gnu_pbds::pairing_heap_tag>;
```

| 操作 | 計算量 | 内容 |
| --- | --- | --- |
| `auto it = pq.push(x)` | $O(1)$ | 要素追加し `point_iterator` を返す |
| `pq.modify(it, new_val)` | ならし $O(\log N)$ | 任意要素の値を直接変更（Dijkstra 等） |
| `pq.erase(it)` | ならし $O(\log N)$ | 任意要素を直接削除 |
| `pq1.join(pq2)` | $O(1)$ | 2 つのヒープを $O(1)$ で破壊的マージ |
