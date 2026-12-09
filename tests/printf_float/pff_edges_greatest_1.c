#include "test.h"
static double db(uint64_t u) { union { double d; uint64_t u; } x; x.u = u; return x.d; }

int main(void) {
    { volatile double v = db(0x7FEFFFFFFFFFFFFFULL);
      printf("[%e]", v);
      printf("[%.17g]", v);
      printf("[%g]", v);
      printf("[%a]", v);
      printf("[%.0f]", v);
      printf("[%f]", v);
      printf("[%#.3e]", v);
      printf("[%.30e]", v);
      printf("[%G]", v);
      putchar('\n'); }
    return 0;
}
