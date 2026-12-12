// swab: an even count copies every pair exchanged and writes nothing past it; an odd count does
// count - 1 and leaves the last byte of the destination alone; 1, 0 and a negative count write
// nothing; twice gives the bytes back; errno is not touched.
#include "test.h"
#include "fd_prelude.h"
#include <unistd.h>
#include <errno.h>

static const unsigned char src[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };

static void run(ssize_t n) {
    unsigned char d[10];

    memset(d, 0xEE, sizeof d);
    swab(src, d + 1, n);
    bytes(d, 10); eol();
}

int main(void) {
    unsigned char d[8], e[8];
    char t[7] = "......";

    errno = 0;
    run(8); run(7); run(2); run(1); run(0); run(-1); run(-8);
    swab(src, d, 8); swab(d, e, 8); pd(memcmp(e, src, 8) == 0);
    swab("abcdef", t, 6); ps(t); putchar(' '); pd(errno); eol();
    return 0;
}
