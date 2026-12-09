// What `vsnprintf` reads is the caller's `va_list`, and two calls over two `va_copy`s read the same
// arguments: the C99 §7.15.1.2 way to measure, then format.
#include "test.h"
#include <stdarg.h>
static int twice(char *s, size_t k, const char *fmt, ...) {
    va_list ap, aq; int need, got;
    va_start(ap, fmt); va_copy(aq, ap);
    need = vsnprintf(NULL, 0, fmt, ap);
    got = need < (int)k ? vsnprintf(s, k, fmt, aq) : -1;
    va_end(aq); va_end(ap);
    pd((int16_t)need); pd((int16_t)got);
    return got;
}
int main(void) {
    char buf[16];
    twice(buf, sizeof buf, "%s=%04x", "key", 0x2au); ps(buf); nl();
    twice(buf, 4, "%d", 12345); nl();
    return 0;
}
