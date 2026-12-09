// The extremes of every integer conversion together, through `sprintf`, whose longest output is
// `%o` of 65535 and `%d` of -32768 at six bytes each.
#include "test.h"
int main(void) {
    char buf[64];
    int n = sprintf(buf, "%d %d %u %o %x %X %+d", (int)INT16_MIN, (int)INT16_MAX, (unsigned)UINT16_MAX, (unsigned)UINT16_MAX,
        (unsigned)UINT16_MAX, (unsigned)UINT16_MAX, 0);
    ps(buf); nl(); pd((int16_t)n);
    return 0;
}
