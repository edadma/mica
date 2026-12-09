// The `v` forms over a `va_list` that a program's own variadic function made.
#include "test.h"
#include <stdarg.h>
static int say(const char *fmt, ...) { va_list ap; int n; va_start(ap, fmt); n = vprintf(fmt, ap); va_end(ap); return n; }
static int into(char *s, const char *fmt, ...) { va_list ap; int n; va_start(ap, fmt); n = vsprintf(s, fmt, ap); va_end(ap); return n; }
static int into_n(char *s, size_t k, const char *fmt, ...) { va_list ap; int n; va_start(ap, fmt); n = vsnprintf(s, k, fmt, ap); va_end(ap); return n; }
int main(void) {
    char buf[16];
    pd((int16_t)say("[%d %s]", -1, "x")); nl();
    pd((int16_t)into(buf, "%u-%c", 9u, 'q')); ps(buf); nl();
    pd((int16_t)into_n(buf, 4, "%x%x", 0xabu, 0xcdu)); ps(buf); nl();
    return 0;
}
