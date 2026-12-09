#include "test.h"
static double db(uint64_t u) { union { double d; uint64_t u; } x; x.u = u; return x.d; }

int main(void) {
    { volatile double v = 1e300;
      printf("[%e]", v);
      printf("[%.17g]", v);
      printf("[%g]", v);
      printf("[%a]", v);
      printf("[%.0f]", v);
      putchar('\n'); }
    return 0;
}
