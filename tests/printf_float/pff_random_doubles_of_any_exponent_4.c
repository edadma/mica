#include "test.h"
static double db(uint64_t u) { union { double d; uint64_t u; } x; x.u = u; return x.d; }

int main(void) {
    { volatile double v = db(0xB1FE9C487D792012ULL);
      printf("[%.17g]", v);
      printf("[%.25e]", v);
      printf("[%a]", v);
      printf("[%g]", v);
      putchar('\n'); }
    { volatile double v = db(0xFF4DB2AB1F151279ULL);
      printf("[%.17g]", v);
      printf("[%.25e]", v);
      printf("[%a]", v);
      printf("[%g]", v);
      putchar('\n'); }
    return 0;
}
