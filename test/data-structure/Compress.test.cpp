// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/data-structure/Compress.hpp"

int main() {
   Compress<ll> c({30, 10, 20, 10, 50});
   c.add(20);
   c.add(-5);
   c.build();
   assert(c.size() == 5);
   assert(c.get(-5) == 0 && c.get(10) == 1 && c.get(20) == 2 && c.get(30) == 3 && c.get(50) == 4);
   assert(c.inv(2) == 20);
   return 0;
}
