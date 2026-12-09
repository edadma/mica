#include "test.h"
static double db(uint64_t u) { union { double d; uint64_t u; } x; x.u = u; return x.d; }

int main(void) {
    printf("%.1074e\n", db(1));
    printf("%.55f|%.0f|%.0f|%.1f|%.2f|%.17g|%.0f\n", 0.1, 0.5, 2.5, 0.25, 0.125, 1e23, 1e23);
    return 0;
}
