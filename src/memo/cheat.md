#### C++20 → `gnu++17` 書き換え早見表

| C++20 / 23 の書き方 | `gnu++17` での対応（`x > 0` 注意） |
| --- | --- |
| `popcount(x)` | `__builtin_popcountll(x)`（32bit は `ll` なし） |
| `countr_zero(x)` | `x ? __builtin_ctzll(x) : 64` |
| `countl_zero(x)` | `x ? __builtin_clzll(x) : 64` |
| `bit_width(x)` | `x ? __lg(x) + 1 : 0`（最上位 1 は `__lg(x)`） |
| `bit_floor(x)` | `x ? 1ULL << __lg(x) : 0` |
| `bit_ceil(x)` | `x <= 1 ? 1ULL : 1ULL << (__lg(x - 1) + 1)` |
| `has_single_bit(x)` | `x > 0 && (x & (x - 1)) == 0` |
| `ssize(a)` | `sz(a)`（= `ll(a.size())`） |
| `s.contains(x)` (`set`/`map`) | `s.count(x)` / `s.find(x) != s.end()` |
| `s.contains(t)` (`string`) | `s.find(t) != string::npos` |
| `s.starts_with(t)` | `s.rfind(t, 0) == 0` |
| `s.ends_with(t)` | `s.size() >= t.size() && s.compare(s.size() - t.size(), t.size(), t) == 0` |
| `erase(v, x)` / `erase_if` | `v.erase(remove(v.begin(), v.end(), x), v.end())` |
| `ranges::sort(a)` 等 | `sort(a.begin(), a.end())`（`reverse` / `fill` 等も同様） |
| `midpoint(a, b)` / `lerp(a, b, t)` | `a + (b - a) / 2` / `a * (1 - t) + b * t` |
| `numbers::pi` / `numbers::phi` | `acosl(-1)` / `(sqrt(5.0) + 1) / 2` |
| `void f(auto x)` | `template<class T> void f(T x)`（※ラムダの `auto` 引数は OK） |
| `v.emplace_back(a, b)` (構造体) | `v.push_back({a, b})`（コンストラクタ未定義の構造体） |

#### ビット演算・STL 小技

- **部分集合列挙**（`mask` の空でない部分集合を降順に列挙、全体で $O(3^N)$）:
  `for(int s = mask; s > 0; s = (s - 1) & mask)`
- **サイズ $k$ の部分集合列挙（Gosper's hack）**:
  `int c = s & -s, r = s + c; s = (((r ^ s) >> 2) / c) | r;`（初期値 `s = (1 << k) - 1`、`s < (1 << n)` の間）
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
