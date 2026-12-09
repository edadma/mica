#include "test.h"
static double db(uint64_t u) { union { double d; uint64_t u; } x; x.u = u; return x.d; }

int main(void) {
    double i = db(0x7FF0000000000000ull);
    printf("[%f][%e][%g][%a][%F][%E][%G][%A][%f][%+f][% f][%010f][%-10f|][%+010F][%.3f][%#g]\n", i, i, i, i, i, i, i, i, -i, i, i, i, i, i, i, i);
    return 0;
}
