// A null `%s` is undefined in C; this library writes `(null)`, cut by a precision like any string
// (`docs/libc.md` § printf subset). Hosts differ (glibc writes nothing for a precision under 6), so it
// is held to the text.
#include "test.h"
int main(void) {
    const char *p = 0;
    int n = printf("[%s] [%.3s] [%8s] [%-8s] [%.0s]", p, p, p, p, p);
    nl(); pd((int16_t)n);
    return 0;
}
