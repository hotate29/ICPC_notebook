#### コンパイル・実行・計測（ジャッジ: `g++ -g -O2 -std=gnu++20 -static`）

```sh
# 強力デバッグ（配列外・UB・符号付き溢れ・STL破壊を即検出）
g++ -std=gnu++20 -O2 -g -Wall -Wextra -Wshadow -Wconversion \
    -fsanitize=address,undefined -D_GLIBCXX_DEBUG -DLOCAL a.cpp
# スタック上限解放（深い再帰での RE 対策）
ulimit -s unlimited
# 実行時間・最大メモリ使用量の計測
/usr/bin/time -v ./a.out < in.txt
# 写経ミスの確認（PDF 見出しの md5 と一致するか比較）
cat file.hpp | sh hash.sh
```

- 提出前に `-fsanitize=...` / `-D_GLIBCXX_DEBUG` は外して速度を確認する（実行が 2〜5 倍遅くなる）

#### GDB クイックリファレンス

```sh
gdb -ex "run < in.txt" ./a.out   # 起動して即実行（RE 箇所で自動停止）
```

| コマンド | 動作 |
| --- | --- |
| `bt` / `f N` | バックトレース表示 / スタックフレーム `N` へ移動 |
| `p x` / `p *a@10` | 変数 `x` の値 / 配列 `a[0..9]` を表示 |
| `b a.cpp:42` / `b 42 if i==5` | 行番号にブレークポイント（条件付き可） |
| `c` / `n` / `s` | 続行 / 次の行（関数跨ぐ） / ステップイン |
| `watch x` | 変数 `x` が書き換わった瞬間に停止 |
| `Ctrl+C` → `bt` | **無限ループ / TLE している行を即特定** |

#### 簡易デバッグ出力・NaN 検出

```cpp
#ifdef LOCAL
#define dbg(x) cerr << #x << " = " << (x) << '\n'
#define dbgv(v) do { cerr << #v << ":"; \
   for(auto& _e : (v)) cerr << ' ' << _e; cerr << '\n'; } while(0)
#else
#define dbg(x) ((void)0)
#define dbgv(v) ((void)0)
#endif
// 浮動小数点の NaN / Inf / 0除算発生瞬間に SIGFPE で落とす (<cfenv>)
// feenableexcept(FE_INVALID | FE_OVERFLOW | FE_DIVBYZERO);
```

#### WA チェックリスト

- **オーバーフロー**: `1LL << k` の `LL` 忘れ、`int * int`、`INF` が小さすぎ / `INF + INF` で溢れ
- **負数**: `a % mod` が負になる、負の除算は 0 方向丸め（床除算でない）
- **複数テストケース**: グローバル配列・変数の初期化漏れ、途中 `return` で残り入力を読み飛ばす
- **境界・添字**: 0-index / 1-index ズレ、`[l, r)` と `[l, r]` の混在、二分探索の初期 `lo / hi` と単調性
- **グラフの前提**: 非連結・多重辺・自己ループ・孤立点・有向/無向の取り違え
- **実数・幾何**: `fixed << setprecision(12)`、`-0.000000` 対策、`sqrt(max(0.0L, x))`、`acos(clamp(x, -1.0L, 1.0L))`
- **コーナーケース**: $N = 0, 1, 2$、全要素同値、答えが $0$ / 負 / 最大値、すでに条件を満たす入力

#### RE チェックリスト

- **配列外参照**: 負の添字、`v.size() - 1` の符号なしアンダーフロー（`sz(v) - 1` を使う）
- **空コンテナ参照**: 空の `vector` / `queue` / `pq` / `set` に対する `.back()`, `.top()`, `.pop()`, `*begin()`
- **ソート比較関数**: `cmp(a, a)` が `true`（`<=` を書いてしまった等）だと `std::sort` が範囲外アクセスで SEGV
- **その他**: ゼロ除算（`% 0`, `/ 0`）、再帰深すぎ（スタック溢れ）、`__lg(0)`

#### TLE / MLE チェックリスト

- **入出力**: `endl` の連発（`'\n'` を使う）、`cin.tie(0)` 忘れ
- **STL の罠**: `std::lower_bound(all(s), x)` は `set/map` で $O(N)$（`s.lower_bound(x)` を使う）、`unordered_map` ハック（`pbds.hpp` の `HashSet` を使う）、関数の引数で `vector` / `string` を値渡し
- **目安**: 1 秒 $\approx 10^8$ 演算 / `ll` $10^7$ 個 $\approx 80\text{ MB}$、`int` $10^7$ 個 $\approx 40\text{ MB}$

#### ストレスチェック & 本ライブラリ固有の注意点

- **ランダムテスト**: 愚直解 `naive` と小入力 ($N \le 6$＋境界値) を出す `gen` を用意し `while ./gen > in && diff <(./naive < in) <(./sol < in); do :; done` で最小反例を見つける
- **本ライブラリと ACL の違いに注意**:
  - `UnionFind` は `find` (= `leader`)、`merge` は `bool` 返却（新規連結なら `true`）
  - `Dinic` は `add` / `flow`、最小カットの $s$ 側は `flow(s, t)` 後の `lv[v] < 0`
  - `mm` (`modint.hpp`) は値 `.x`、`==` / `!=` / 単項 `-` 未定義
  - `FFT` は `conv(V<mm>, V<mm>)`、`SA(s)` は `{sa, lcp}` 同時返却、`Zalgorithm` は `Z(s)`
  - `SegTree` / `LazySegTree` の `max_right` / `min_left` はラムダを第 2 引数で渡す
  - `MinCostFlow::flow(s, t, limit, has_neg)` は負コスト辺ありなら `has_neg = true`
