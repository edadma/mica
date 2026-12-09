// `l` arguments take four bytes and the others two, so they interleave in any order.
#include "test.h"
int main(void) { printf("%d %ld %u %lx %c %lu %s %li", -1, -1L, 65535u, 0x12345678ul, 'z', 65536ul, "s", (long)INT16_MIN); return 0; }
