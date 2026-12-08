// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include <cassert>
#include "src/modint/modint.hpp"
#include "src/math/Matrix.hpp"

int main() {
   Matrix<mm> M(2, 2);
   M[0][0] = 1, M[0][1] = 1, M[1][0] = 1, M[1][1] = 0;
   auto P = M.pow(10);
   assert(P[0][1].x == 55);
   auto I = M.pow(0);
   assert(I[0][0].x == 1 && I[0][1].x == 0 && I[1][0].x == 0 && I[1][1].x == 1);
   return 0;
}
