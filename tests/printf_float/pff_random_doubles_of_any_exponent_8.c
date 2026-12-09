#include "test.h"
static double db(uint64_t u) { union { double d; uint64_t u; } x; x.u = u; return x.d; }

int main(void) {
    { volatile double v = db(0x9C57783F5A59D2FAULL);
      printf("[%.17g]", v);
      printf("[%.25e]", v);
      printf("[%a]", v);
      printf("[%g]", v);
      putchar('\n'); }
    { volatile double v = db(0xEFB9AB506C5D9D41ULL);
      printf("[%.17g]", v);
      printf("[%.25e]", v);
      printf("[%a]", v);
      printf("[%g]", v);
      putchar('\n'); }
    return 0;
}
