#include "test.h"
static double db(uint64_t u) { union { double d; uint64_t u; } x; x.u = u; return x.d; }

int main(void) {
    printf("%.1074f\n", db(1));
    printf("%.766e\n", db(0x000FFFFFFFFFFFFFull));
    printf("%f\n%.0f\n", db(0x7FEFFFFFFFFFFFFFull), 1e308);
    printf("%.40e|%.40e|%.30f\n", db(1), db(2), 1e-300);
    return 0;
}
