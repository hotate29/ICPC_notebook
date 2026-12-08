---
title: Union-Find (DSU)
documentation_of: //src/data-structure/UnionFind.hpp
---

## 使い方

素集合データ構造（経路圧縮＋サイズによるマージ）。計算量はならし $O(\alpha(n))$ / クエリ。

- `UnionFind(int n)`：$n$ 頂点 0 辺の無向グラフを作る
- `int find(int x)`：頂点 `x` が属する連結成分の代表元を返す（ACL の `leader` に相当）
- `bool same(int a, int b)`：`a` と `b` が同じ連結成分に属するか判定する
- `int size(int x)`：`x` が属する連結成分のサイズを返す
- `bool merge(int a, int b)`：`a` と `b` を連結する（新しく連結されたら `true`、既に連結なら `false` ※ACL と異なり `bool` 返却）
- `vector<vector<int>> groups()`：連結成分ごとの頂点リストを返す（$O(n)$）
