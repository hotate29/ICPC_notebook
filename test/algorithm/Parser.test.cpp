// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/algorithm/Parser.hpp"

int main() {
   Parser p;
   assert(p.eval("1+2*3") == 7);
   assert(p.eval("(1+2)*3") == 9);
   assert(p.eval("-3+10/2*(4-1)") == 12);
   assert(p.eval("--5+(-2)*(-3)") == 11);
   return 0;
}
