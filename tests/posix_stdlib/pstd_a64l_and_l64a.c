// a64l and l64a (POSIX.1-2024 a64l): the digits '.', '/', 0-9, A-Z and a-z are 0 to 63, the least
// significant first; a64l reads at most six, stops at the first character that is no digit (the
// characters beside each run of digits among them), answers 0 for an empty string, and answers the 32
// bits as a signed long; l64a writes no digit past the last that is not zero, so 0 is the empty
// string, writes a negative value as its 32 bits, and answers the same buffer each call. Each long
// prints as its high and low 16 bits.
#include "test.h"
#define nl() ps(".\n")
static void pl(long v) { unsigned long u = (unsigned long)v; pu((uint16_t)(u >> 16)); pu((uint16_t)u); }
static void q(const char *s) { putchar('['); ps(s); ps("] "); }
int main(void) {
    pl(a64l("")); pl(a64l(".")); pl(a64l("/")); pl(a64l("0")); pl(a64l("9")); pl(a64l("A")); pl(a64l("Z"));
    pl(a64l("a")); pl(a64l("z")); nl();
    pl(a64l("./")); pl(a64l("zzzzz/")); pl(a64l("zzzzz1")); pl(a64l("zzzzzz")); pd(a64l("zzzzz1") == -1L); nl();
    pl(a64l("//////")); pl(a64l("//////9")); pl(a64l("/.....z")); pl(a64l("A B")); pl(a64l("/-/")); pl(a64l("/:"));
    pl(a64l("/@")); pl(a64l("/[")); pl(a64l("/`")); pl(a64l("/{")); nl();
    q(l64a(0)); q(l64a(1)); q(l64a(12)); q(l64a(64)); q(l64a(4032)); q(l64a(4095)); q(l64a(1090785345L));
    q(l64a(0x7FFFFFFFL)); q(l64a(-1L)); q(l64a(-2147483647L - 1)); nl();
    pd(a64l(l64a(123456789L)) == 123456789L); pd(a64l(l64a(-2L)) == -2L);
    pd(a64l(l64a(-2147483647L - 1)) == -2147483647L - 1); pd(l64a(1) == l64a(2)); q(l64a(2)); nl();
    return 0;
}
