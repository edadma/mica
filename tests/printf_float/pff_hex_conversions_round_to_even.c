#include "test.h"
static double db(uint64_t u) { union { double d; uint64_t u; } x; x.u = u; return x.d; }

int main(void) {
    printf("[%.0a][%.0a][%.0a][%.0a][%.0a][%.1a][%.1a][%.1a][%.1a]\n", 1.5, 2.5, 3.0, 0x1.4p0, 0x1.cp0, 0x1.18p0, 0x1.28p0, 0x1.38p0, 0x1.f8p0);
    printf("[%.2a][%.12a][%.12a][%.0a][%.1a][%.3a][%.0A]\n", 0x1.ff8p0, 0x1.0000000000008p0, 0x1.0000000000018p0, db(1), db(3), db(0x000FFFFFFFFFFFFFull), -1.5);
    printf("[%.13a][%.20a][%a][%a][%A][%.0a][%#.0a]\n", 0.1, 0.1, db(0x000FFFFFFFFFFFFFull), db(1), -db(2), 0.0, 0.0);
    return 0;
}
