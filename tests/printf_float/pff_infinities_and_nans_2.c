#include "test.h"
static double db(uint64_t u) { union { double d; uint64_t u; } x; x.u = u; return x.d; }

int main(void) {
    double n = db(0x7FF8000000000000ull), q = db(0xFFF8000000000001ull);
    printf("[%f][%e][%g][%a][%F][%E][%G][%A]\n", n, n, n, n, n, n, n, n);
    printf("[%f][%+f][% f][%010f][%-6f|][%+e][%F][%.2f]\n", q, n, n, n, n, q, q, q);
    return 0;
}
