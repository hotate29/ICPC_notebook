// Trie 木 & Aho-Corasick (複数パターン検索オートマトン): O(sum |S| * SIGMA)
// テンプレート引数: SIGMA = 文字種数, BASE = 基準文字 ('a' など)
template<int SIGMA = 26, char BASE = 'a'> struct AhoCorasick {
   struct Node {
      array<int, SIGMA> nxt;
      int fail = 0, cnt = 0;  // cnt: この状態でマッチするパターン数 (build 後)
      Node() { nxt.fill(-1); }
   };
   V<Node> tr;
   AhoCorasick() : tr(1) {}
   int insert(const string& s) {  // 文字列を追加し終端ノード番号を返す
      int u = 0;
      each(ch, s) {
         int c = ch - BASE;
         if(tr[u].nxt[c] == -1) tr[u].nxt[c] = sz(tr), tr.emplace_back();
         u = tr[u].nxt[c];
      }
      tr[u].cnt++;
      return u;
   }
   void build() {  // 失敗辺を構築し遷移表を完全オートマトン化
      queue<int> q;
      rep(c, 0, SIGMA) {
         int& v = tr[0].nxt[c];
         if(v != -1) q.push(v);
         else v = 0;
      }
      while(!q.empty()) {
         int u = q.front();
         q.pop();
         rep(c, 0, SIGMA) {
            int& v = tr[u].nxt[c];
            if(v != -1) {
               tr[v].fail = tr[tr[u].fail].nxt[c];
               tr[v].cnt += tr[tr[v].fail].cnt;
               q.push(v);
            } else v = tr[tr[u].fail].nxt[c];
         }
      }
   }
   int step(int u, char ch) const { return tr[u].nxt[ch - BASE]; }
   ll count_matches(const string& text) const {
      int u = 0;
      ll res = 0;
      each(ch, text) u = step(u, ch), res += tr[u].cnt;
      return res;
   }
};
