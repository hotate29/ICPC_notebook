#### ビット演算（`gnu++17`）

- **部分集合列挙**（`mask` の空でない部分集合を降順に列挙、全体で $O(3^N)$）:
  `for(int s = mask; s > 0; s = (s - 1) & mask)`
- **サイズ $k$ の部分集合列挙（Gosper's hack）**:
  `int c = s & -s, r = s + c; s = (((r ^ s) >> 2) / c) | r;`（初期値 `s = (1 << k) - 1`、`s < (1 << n)` の間）
- **組み込みビット関数（64bit は末尾に `ll`、0 渡しは `ctz/clz/__lg` 未定義に注意）**:
  - `__builtin_popcountll(x)`: 立っている bit 数
  - `__builtin_ctzll(x)`: 末尾の 0 の個数（最下位 1 の位置）
  - `__builtin_clzll(x)`: 先頭の 0 の個数（64bit なので最上位 1 の位置は `63 - __builtin_clzll(x)`）
  - `__lg(x)`: $\lfloor \log_2 x \rfloor$（`x > 0`）

#### C++ STL・`bitset` 小技

- **`bitset` の立っている bit だけ走査**:
  `for(size_t i = bs._Find_first(); i < bs.size(); i = bs._Find_next(i))`
- **配列の部分ソート・順列**:
  - `nth_element(a.begin(), a.begin() + k, a.end())`: $k$ 番目だけ $O(N)$ で確定
  - `do { ... } while(next_permutation(a.begin(), a.end()));`（事前に `sort` 必須）
  - `auto [mn, mx] = minmax_element(a.begin(), a.end());`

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
