// 再帰下降構文解析 (四則演算・括弧・単項マイナス対応)
// 文字列末尾は '\0' 前提。複数文字演算子 (例: "->") は consume(s, "->") を使用
struct Parser {
   using State = string::const_iterator;
   struct ParseError {};
   void consume(State& s, const string& expected) {
      each(c, expected) {
         if(*s != c) throw ParseError();
         ++s;
      }
   }
   ll number(State& s) {
      ll r = 0;
      while(isdigit(*s)) r = r * 10 + (*s++ - '0');
      return r;
   }
   ll factor(State& s) {
      if(*s == '-') {
         ++s;
         return -factor(s);
      }
      if(*s == '(') {
         ++s;
         ll r = expr(s);
         consume(s, ")");
         return r;
      }
      return number(s);
   }
   ll term(State& s) {
      ll r = factor(s);
      while(*s == '*' || *s == '/') {
         char op = *s++;
         ll x = factor(s);
         r = op == '*' ? r * x : r / x;
      }
      return r;
   }
   ll expr(State& s) {
      ll r = term(s);
      while(*s == '+' || *s == '-') {
         char op = *s++;
         ll x = term(s);
         r = op == '+' ? r + x : r - x;
      }
      return r;
   }
   ll eval(const string& str) {
      State s = str.begin();
      return expr(s);
   }
};
