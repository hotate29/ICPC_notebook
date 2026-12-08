// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/flow/Dinic.hpp"
#include "src/flow/LowerBoundFlow.hpp"

int main() {
   // 0 -> 1 [2, 5], 1 -> 2 [1, 4], 0 -> 2 [0, 3] => min s-t flow = 2, max s-t flow = 7
   {
      LowerBoundFlow f1(3), f2(3);
      for(auto* f : {&f1, &f2}) {
         f->add(0, 1, 2, 5);
         f->add(1, 2, 1, 4);
         f->add(0, 2, 0, 3);
      }
      assert(f1.max_flow(0, 2) == 7);
      assert(f2.min_flow(0, 2) == 2);
   }
   // Infeasible: 0 -> 1 [5, 5], 1 -> 2 [0, 3]
   {
      LowerBoundFlow f(3);
      f.add(0, 1, 5, 5);
      f.add(1, 2, 0, 3);
      assert(f.max_flow(0, 2) == -1);
   }
   return 0;
}
