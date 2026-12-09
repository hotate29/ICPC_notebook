#### ビット演算・`<bit>` (C++20)

- **部分集合列挙**（`mask` の空でない部分集合を降順に列挙、全体で $O(3^N)$）:
  `for(int s = mask; s > 0; s = (s - 1) & mask)`
- **サイズ $k$ の部分集合列挙（Gosper's hack）**:
  `int c = s & -s, r = s + c; s = (((r ^ s) >> 2) / c) | r;`（初期値 `s = (1 << k) - 1`、`s < (1 << n)` の間）
- **`<bit>`（符号なし型 `uint64_t` 等を渡す）**:
  - `popcount(x)`: 立っている bit 数 / `countr_zero(x)`: 末尾の 0 の個数（LSB 位置）
  - `countl_zero(x)`: 先頭の 0 の個数 / `bit_width(x)`: 表現に必要な bit 数（$\lfloor \log_2 x \rfloor + 1$、`0` は `0`）
  - `bit_ceil(x)` / `bit_floor(x)`: $x$ 以上の最小 / $x$ 以下の最大の 2 べき

#### C++ STL・`bitset`・ラムダ再帰

- **`bitset` の立っている bit だけ走査**:
  `for(size_t i = bs._Find_first(); i < bs.size(); i = bs._Find_next(i))`
- **配列の部分ソート・順列**:
  - `nth_element(a.begin(), a.begin() + k, a.end())`: $k$ 番目だけ $O(N)$ で確定
  - `do { ... } while(next_permutation(a.begin(), a.end()));`（事前に `sort` 必須）
  - `auto [mn, mx] = minmax_element(a.begin(), a.end());`
- **ラムダ再帰（`auto&& self` 方式：`std::function` より高速、戻り値型 `-> T` を明示）**:

```cpp
auto dfs = [&](auto&& self, int v, int p) -> ll {
   ll res = 1;
   for(int to : g[v]) if(to != p) res += self(self, to, v);
   return res;
};
ll ans = dfs(dfs, 0, -1);
```

#### ゲーム理論（Nim・Grundy 数）

- **Nim**: 山のサイズ $a_1, \dots, a_n$ の XOR 和 $a_1 \oplus \dots \oplus a_n \neq 0$ なら先手勝ち、$= 0$ なら後手勝ち
- **Grundy 数**: 遷移先状態の Grundy 数の $\text{mex}$（含まれない最小の非負整数）。終了状態は $0$
- **独立なゲームの和**: 全体の Grundy 数 $=$ 各ゲームの Grundy 数の XOR 和
- **誤 Nim（最後を取ったら負け）**: 全ての山が $1$ 以下なら「山の数が偶数で先手勝ち」、それ以外は通常 Nim と同じ

#### サイコロ 6 面回転テーブル（ICPC 定番）

面番号 `d = {0:上(Top), 1:手前(South), 2:右(East), 3:左(West), 4:奥(North), 5:下(Bottom)}`（対面は `(0,5), (1,4), (2,3)`）

| 回転方向 | 回転後の `{0, 1, 2, 3, 4, 5}` |
| --- | --- |
| 手前 (South) に転がす | `{d[4], d[0], d[2], d[3], d[5], d[1]}` |
| 奥 (North) に転がす | `{d[1], d[5], d[2], d[3], d[0], d[4]}` |
| 右 (East) に転がす | `{d[3], d[1], d[0], d[5], d[4], d[2]}` |
| 左 (West) に転がす | `{d[2], d[1], d[5], d[0], d[4], d[3]}` |
| 上から見て時計回り $90^\circ$ | `{d[0], d[2], d[4], d[1], d[3], d[5]}` |

- 全 24 姿勢の列挙: 6 面それぞれを上に持ってくる（そのまま / S / N / E / W / SS）× 時計回り 4 通り
