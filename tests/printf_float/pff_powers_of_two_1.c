#include "test.h"
static double db(uint64_t u) { union { double d; uint64_t u; } x; x.u = u; return x.d; }

int main(void) {
    { volatile double v = 0x1p1023;
      printf("[%e]", v);
      printf("[%.17g]", v);
      printf("[%g]", v);
      printf("[%a]", v);
      printf("[%.20e]", v);
      putchar('\n'); }
    { volatile double v = 0x1p-1022;
      printf("[%e]", v);
      printf("[%.17g]", v);
      printf("[%g]", v);
      printf("[%a]", v);
      printf("[%.20e]", v);
      putchar('\n'); }
    return 0;
}
