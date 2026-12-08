// Warshall-Floyd 法 (全点対最短路): O(V^3)
// 初期値: d[i][i] = 0, 辺なし INF。負閉路判定は d[i][i] < 0
void warshall_floyd(V<V<ll>>& d) {
   int n = sz(d);
   rep(k, 0, n) rep(i, 0, n) if(d[i][k] < INF) rep(j, 0, n) if(d[k][j] < INF) chmin(d[i][j], d[i][k] + d[k][j]);
}
