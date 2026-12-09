#include "test.h"
static double db(uint64_t u) { union { double d; uint64_t u; } x; x.u = u; return x.d; }

int main(void) {
    { volatile double v = 9.995;
      printf("[%.2f]", v);
      printf("[%.1f]", v);
      printf("[%.0f]", v);
      printf("[%.2e]", v);
      printf("[%.1e]", v);
      printf("[%.0e]", v);
      printf("[%g]", v);
      printf("[%.2g]", v);
      printf("[%.1g]", v);
      printf("[%#.2g]", v);
      putchar('\n'); }
    { volatile double v = 99.995;
      printf("[%.2f]", v);
      printf("[%.1f]", v);
      printf("[%.0f]", v);
      printf("[%.2e]", v);
      printf("[%.1e]", v);
      printf("[%.0e]", v);
      printf("[%g]", v);
      printf("[%.2g]", v);
      printf("[%.1g]", v);
      printf("[%#.2g]", v);
      putchar('\n'); }
    { volatile double v = 0.95;
      printf("[%.2f]", v);
      printf("[%.1f]", v);
      printf("[%.0f]", v);
      printf("[%.2e]", v);
      printf("[%.1e]", v);
      printf("[%.0e]", v);
      printf("[%g]", v);
      printf("[%.2g]", v);
      printf("[%.1g]", v);
      printf("[%#.2g]", v);
      putchar('\n'); }
    { volatile double v = 0.995;
      printf("[%.2f]", v);
      printf("[%.1f]", v);
      printf("[%.0f]", v);
      printf("[%.2e]", v);
      printf("[%.1e]", v);
      printf("[%.0e]", v);
      printf("[%g]", v);
      printf("[%.2g]", v);
      printf("[%.1g]", v);
      printf("[%#.2g]", v);
      putchar('\n'); }
    { volatile double v = 9.5;
      printf("[%.2f]", v);
      printf("[%.1f]", v);
      printf("[%.0f]", v);
      printf("[%.2e]", v);
      printf("[%.1e]", v);
      printf("[%.0e]", v);
      printf("[%g]", v);
      printf("[%.2g]", v);
      printf("[%.1g]", v);
      printf("[%#.2g]", v);
      putchar('\n'); }
    { volatile double v = 99999.95;
      printf("[%.2f]", v);
      printf("[%.1f]", v);
      printf("[%.0f]", v);
      printf("[%.2e]", v);
      printf("[%.1e]", v);
      printf("[%.0e]", v);
      printf("[%g]", v);
      printf("[%.2g]", v);
      printf("[%.1g]", v);
      printf("[%#.2g]", v);
      putchar('\n'); }
    { volatile double v = 999999.5;
      printf("[%.2f]", v);
      printf("[%.1f]", v);
      printf("[%.0f]", v);
      printf("[%.2e]", v);
      printf("[%.1e]", v);
      printf("[%.0e]", v);
      printf("[%g]", v);
      printf("[%.2g]", v);
      printf("[%.1g]", v);
      printf("[%#.2g]", v);
      putchar('\n'); }
    { volatile double v = 9.9999999999999999e22;
      printf("[%.2f]", v);
      printf("[%.1f]", v);
      printf("[%.0f]", v);
      printf("[%.2e]", v);
      printf("[%.1e]", v);
      printf("[%.0e]", v);
      printf("[%g]", v);
      printf("[%.2g]", v);
      printf("[%.1g]", v);
      printf("[%#.2g]", v);
      putchar('\n'); }
    { volatile double v = 0.000095;
      printf("[%.2f]", v);
      printf("[%.1f]", v);
      printf("[%.0f]", v);
      printf("[%.2e]", v);
      printf("[%.1e]", v);
      printf("[%.0e]", v);
      printf("[%g]", v);
      printf("[%.2g]", v);
      printf("[%.1g]", v);
      printf("[%#.2g]", v);
      putchar('\n'); }
    { volatile double v = 0.0000999999;
      printf("[%.2f]", v);
      printf("[%.1f]", v);
      printf("[%.0f]", v);
      printf("[%.2e]", v);
      printf("[%.1e]", v);
      printf("[%.0e]", v);
      printf("[%g]", v);
      printf("[%.2g]", v);
      printf("[%.1g]", v);
      printf("[%#.2g]", v);
      putchar('\n'); }
    return 0;
}
