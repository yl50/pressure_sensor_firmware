#include "pressure_reader/FmaConversion.h"
#include <cassert>
#include <cmath>
int main() {
  auto s=decodeFma(0x33,0x33);
  assert(s.valid() && s.counts==13107);
  assert(std::abs(countsToForce(s.counts)-25.)<1e-5);
  assert(countsToForce(3276)==0.f);
  assert(!decodeFma(0x80,0x00).valid());
}
