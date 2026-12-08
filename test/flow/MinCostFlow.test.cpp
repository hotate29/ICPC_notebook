// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/flow/MinCostFlow.hpp"

int main() {
   // Positive costs
   {
      MinCostFlow mcf(4);
      mcf.add_edge(0, 1, 2, 1);
      mcf.add_edge(0, 2, 1, 2);
      mcf.add_edge(1, 2, 1, 1);
      mcf.add_edge(1, 3, 1, 3);
      mcf.add_edge(2, 3, 2, 1);
      auto [fl, cost] = mcf.flow(0, 3, 2);
      assert(fl == 2 && cost == 6);
   }
   // Negative costs (2x2 max weight matching -> negated min cost)
   {
      MinCostFlow mcf(6);
      mcf.add_edge(4, 0, 1, 0), mcf.add_edge(4, 1, 1, 0);
      mcf.add_edge(2, 5, 1, 0), mcf.add_edge(3, 5, 1, 0);
      mcf.add_edge(0, 2, 1, -10), mcf.add_edge(0, 3, 1, -4);
      mcf.add_edge(1, 2, 1, -6), mcf.add_edge(1, 3, 1, -8);
      auto [fl, cost] = mcf.flow(4, 5, 2, true);
      assert(fl == 2 && cost == -18);
   }
   return 0;
}
