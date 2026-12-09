// Truncation may fall inside a conversion's padding, its sign, its prefix or its digits.
#include "test.h"
static void at(size_t n, const char *f, int v) {
    char buf[12];
    int r;
    memset(buf, 'X', sizeof buf);
    r = snprintf(buf, n, f, v);
    pd((int16_t)r); ps(buf); nl();
}
int main(void) {
    at(3, "%6d", -42); at(5, "%6d", -42); at(2, "%+05d", 7); at(3, "%#x", 0xab); at(4, "%#x", 0xab); at(3, "%.5d", 1);
    return 0;
}
