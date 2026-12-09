#include "test.h"
static double db(uint64_t u) { union { double d; uint64_t u; } x; x.u = u; return x.d; }

int main(void) {
    { volatile double v = db(0x0000000000000002ULL);
      printf("[%e]", v);
      printf("[%g]", v);
      printf("[%.17g]", v);
      printf("[%.40e]", v);
      printf("[%a]", v);
      printf("[%.0e]", v);
      printf("[%E]", v);
      putchar('\n'); }
    return 0;
}
