#### 遅延セグ木 定番モノイド・作用素早見表

`LazySegTree<S, op, e, F, mp, comp, id>`（`comp(f, g)` は `g` のあとに `f` を適用）

| 操作 | `S` / `e()` / `op(l, r)` | `F` / `id()` / `mp(f, x)` / `comp(f, g)` |
| --- | --- | --- |
| 区間加算・区間最小 | `ll` / `INF` / `min(l, r)` | `ll` / `0` / `x + f` / `f + g` |
| 区間加算・区間和 | `{s, len}` / `{0, 0}` / `{l.s+r.s, l.len+r.len}` | `ll` / `0` / `{x.s + f*x.len, x.len}` / `f + g` |
| 区間更新・区間最小 | `ll` / `INF` / `min(l, r)` | `ll` / `INF` / `f==INF ? x : f` / `f==INF ? g : f` |
| 区間更新・区間和 | `{s, len}` / `{0, 0}` / 和 | `ll` / `INF` / `f==INF ? x : {f*x.len, x.len}` / `f==INF ? g : f` |
| アフィン ($x \mapsto ax+b$)・区間和 | `{s, len}` / `{0, 0}` / 和 | `{a, b}` / `{1, 0}` / `{f.a*x.s + f.b*x.len, x.len}` / `{f.a*g.a, f.a*g.b + f.b}` |

- 区間和系は初期配列を `{a[i], 1}` で渡すこと（`LazySegTree(n)` のままだと `len = 0` になる）
