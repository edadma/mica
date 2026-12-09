#include "test.h"
static double db(uint64_t u) { union { double d; uint64_t u; } x; x.u = u; return x.d; }

int main(void) {
    { volatile double v = db(0x9612B4B9F107B288ULL);
      printf("[%.17g]", v);
      printf("[%.25e]", v);
      printf("[%a]", v);
      printf("[%g]", v);
      putchar('\n'); }
    { volatile double v = db(0x124B1324707B5B37ULL);
      printf("[%.17g]", v);
      printf("[%.25e]", v);
      printf("[%a]", v);
      printf("[%g]", v);
      putchar('\n'); }
    return 0;
}
