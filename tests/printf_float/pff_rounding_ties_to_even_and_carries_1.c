#include "test.h"
static double db(uint64_t u) { union { double d; uint64_t u; } x; x.u = u; return x.d; }

int main(void) {
    { volatile double v = 0.5;
      printf("[%.0f]", v);
      printf("[%.1f]", v);
      printf("[%.2f]", v);
      printf("[%.0e]", v);
      printf("[%.1e]", v);
      printf("[%.3g]", v);
      printf("[%.1g]", v);
      printf("[%.17g]", v);
      putchar('\n'); }
    { volatile double v = 1.5;
      printf("[%.0f]", v);
      printf("[%.1f]", v);
      printf("[%.2f]", v);
      printf("[%.0e]", v);
      printf("[%.1e]", v);
      printf("[%.3g]", v);
      printf("[%.1g]", v);
      printf("[%.17g]", v);
      putchar('\n'); }
    { volatile double v = 2.5;
      printf("[%.0f]", v);
      printf("[%.1f]", v);
      printf("[%.2f]", v);
      printf("[%.0e]", v);
      printf("[%.1e]", v);
      printf("[%.3g]", v);
      printf("[%.1g]", v);
      printf("[%.17g]", v);
      putchar('\n'); }
    { volatile double v = 3.5;
      printf("[%.0f]", v);
      printf("[%.1f]", v);
      printf("[%.2f]", v);
      printf("[%.0e]", v);
      printf("[%.1e]", v);
      printf("[%.3g]", v);
      printf("[%.1g]", v);
      printf("[%.17g]", v);
      putchar('\n'); }
    { volatile double v = -2.5;
      printf("[%.0f]", v);
      printf("[%.1f]", v);
      printf("[%.2f]", v);
      printf("[%.0e]", v);
      printf("[%.1e]", v);
      printf("[%.3g]", v);
      printf("[%.1g]", v);
      printf("[%.17g]", v);
      putchar('\n'); }
    { volatile double v = 0.125;
      printf("[%.0f]", v);
      printf("[%.1f]", v);
      printf("[%.2f]", v);
      printf("[%.0e]", v);
      printf("[%.1e]", v);
      printf("[%.3g]", v);
      printf("[%.1g]", v);
      printf("[%.17g]", v);
      putchar('\n'); }
    { volatile double v = 0.375;
      printf("[%.0f]", v);
      printf("[%.1f]", v);
      printf("[%.2f]", v);
      printf("[%.0e]", v);
      printf("[%.1e]", v);
      printf("[%.3g]", v);
      printf("[%.1g]", v);
      printf("[%.17g]", v);
      putchar('\n'); }
    { volatile double v = 0.25;
      printf("[%.0f]", v);
      printf("[%.1f]", v);
      printf("[%.2f]", v);
      printf("[%.0e]", v);
      printf("[%.1e]", v);
      printf("[%.3g]", v);
      printf("[%.1g]", v);
      printf("[%.17g]", v);
      putchar('\n'); }
    { volatile double v = 9.5;
      printf("[%.0f]", v);
      printf("[%.1f]", v);
      printf("[%.2f]", v);
      printf("[%.0e]", v);
      printf("[%.1e]", v);
      printf("[%.3g]", v);
      printf("[%.1g]", v);
      printf("[%.17g]", v);
      putchar('\n'); }
    { volatile double v = 99.5;
      printf("[%.0f]", v);
      printf("[%.1f]", v);
      printf("[%.2f]", v);
      printf("[%.0e]", v);
      printf("[%.1e]", v);
      printf("[%.3g]", v);
      printf("[%.1g]", v);
      printf("[%.17g]", v);
      putchar('\n'); }
    { volatile double v = 999.5;
      printf("[%.0f]", v);
      printf("[%.1f]", v);
      printf("[%.2f]", v);
      printf("[%.0e]", v);
      printf("[%.1e]", v);
      printf("[%.3g]", v);
      printf("[%.1g]", v);
      printf("[%.17g]", v);
      putchar('\n'); }
    { volatile double v = 0.0625;
      printf("[%.0f]", v);
      printf("[%.1f]", v);
      printf("[%.2f]", v);
      printf("[%.0e]", v);
      printf("[%.1e]", v);
      printf("[%.3g]", v);
      printf("[%.1g]", v);
      printf("[%.17g]", v);
      putchar('\n'); }
    { volatile double v = 1e21 + 0.5 * 0;
      printf("[%.0f]", v);
      printf("[%.1f]", v);
      printf("[%.2f]", v);
      printf("[%.0e]", v);
      printf("[%.1e]", v);
      printf("[%.3g]", v);
      printf("[%.1g]", v);
      printf("[%.17g]", v);
      putchar('\n'); }
    { volatile double v = 12345.5;
      printf("[%.0f]", v);
      printf("[%.1f]", v);
      printf("[%.2f]", v);
      printf("[%.0e]", v);
      printf("[%.1e]", v);
      printf("[%.3g]", v);
      printf("[%.1g]", v);
      printf("[%.17g]", v);
      putchar('\n'); }
    { volatile double v = 1.25;
      printf("[%.0f]", v);
      printf("[%.1f]", v);
      printf("[%.2f]", v);
      printf("[%.0e]", v);
      printf("[%.1e]", v);
      printf("[%.3g]", v);
      printf("[%.1g]", v);
      printf("[%.17g]", v);
      putchar('\n'); }
    { volatile double v = -0.75;
      printf("[%.0f]", v);
      printf("[%.1f]", v);
      printf("[%.2f]", v);
      printf("[%.0e]", v);
      printf("[%.1e]", v);
      printf("[%.3g]", v);
      printf("[%.1g]", v);
      printf("[%.17g]", v);
      putchar('\n'); }
    { volatile double v = 4503599627370496.5;
      printf("[%.0f]", v);
      printf("[%.1f]", v);
      printf("[%.2f]", v);
      printf("[%.0e]", v);
      printf("[%.1e]", v);
      printf("[%.3g]", v);
      printf("[%.1g]", v);
      printf("[%.17g]", v);
      putchar('\n'); }
    { volatile double v = 9007199254740993.0;
      printf("[%.0f]", v);
      printf("[%.1f]", v);
      printf("[%.2f]", v);
      printf("[%.0e]", v);
      printf("[%.1e]", v);
      printf("[%.3g]", v);
      printf("[%.1g]", v);
      printf("[%.17g]", v);
      putchar('\n'); }
    return 0;
}
