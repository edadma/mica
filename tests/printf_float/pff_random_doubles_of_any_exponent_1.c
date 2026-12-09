#include "test.h"
static double db(uint64_t u) { union { double d; uint64_t u; } x; x.u = u; return x.d; }

int main(void) {
    { volatile double v = db(0x7283FE622174B76CULL);
      printf("[%.17g]", v);
      printf("[%.25e]", v);
      printf("[%a]", v);
      printf("[%g]", v);
      putchar('\n'); }
    { volatile double v = db(0x2AFB2EB691C6534BULL);
      printf("[%.17g]", v);
      printf("[%.25e]", v);
      printf("[%a]", v);
      printf("[%g]", v);
      putchar('\n'); }
    return 0;
}
