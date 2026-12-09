#include "test.h"
static double db(uint64_t u) { union { double d; uint64_t u; } x; x.u = u; return x.d; }

int main(void) {
    { volatile double v = 1e15;
      printf("[%e]", v);
      printf("[%.17g]", v);
      printf("[%f]", v);
      printf("[%g]", v);
      printf("[%a]", v);
      printf("[%.0e]", v);
      printf("[%.25e]", v);
      putchar('\n'); }
    { volatile double v = 1e16;
      printf("[%e]", v);
      printf("[%.17g]", v);
      printf("[%f]", v);
      printf("[%g]", v);
      printf("[%a]", v);
      printf("[%.0e]", v);
      printf("[%.25e]", v);
      putchar('\n'); }
    { volatile double v = 1e17;
      printf("[%e]", v);
      printf("[%.17g]", v);
      printf("[%f]", v);
      printf("[%g]", v);
      printf("[%a]", v);
      printf("[%.0e]", v);
      printf("[%.25e]", v);
      putchar('\n'); }
    { volatile double v = 1e21;
      printf("[%e]", v);
      printf("[%.17g]", v);
      printf("[%f]", v);
      printf("[%g]", v);
      printf("[%a]", v);
      printf("[%.0e]", v);
      printf("[%.25e]", v);
      putchar('\n'); }
    { volatile double v = 1e22;
      printf("[%e]", v);
      printf("[%.17g]", v);
      printf("[%f]", v);
      printf("[%g]", v);
      printf("[%a]", v);
      printf("[%.0e]", v);
      printf("[%.25e]", v);
      putchar('\n'); }
    { volatile double v = 1e23;
      printf("[%e]", v);
      printf("[%.17g]", v);
      printf("[%f]", v);
      printf("[%g]", v);
      printf("[%a]", v);
      printf("[%.0e]", v);
      printf("[%.25e]", v);
      putchar('\n'); }
    return 0;
}
