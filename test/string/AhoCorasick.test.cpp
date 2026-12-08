// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/string/AhoCorasick.hpp"

int main() {
   AhoCorasick<> ac;
   V<string> pats = {"a", "ab", "bab", "bc", "bca", "c", "caa"};
   each(p, pats) ac.insert(p);
   ac.build();
   string text = "abccab";
   ll brute = 0;
   rep(i, 0, sz(text)) each(p, pats) if(text.substr(i, sz(p)) == p) brute++;
   assert(ac.count_matches(text) == brute);
   return 0;
}
