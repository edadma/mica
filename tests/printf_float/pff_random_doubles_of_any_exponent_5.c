#include "test.h"
static double db(uint64_t u) { union { double d; uint64_t u; } x; x.u = u; return x.d; }

int main(void) {
    { volatile double v = db(0x47BCB4038EB2C794ULL);
      printf("[%.17g]", v);
      printf("[%.25e]", v);
      printf("[%a]", v);
      printf("[%g]", v);
      putchar('\n'); }
    { volatile double v = db(0xA3682A3BD6FB0253ULL);
      printf("[%.17g]", v);
      printf("[%.25e]", v);
      printf("[%a]", v);
      printf("[%g]", v);
      putchar('\n'); }
    return 0;
}
