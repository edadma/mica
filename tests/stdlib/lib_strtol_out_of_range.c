// Past `long`, `strtol` answers `LONG_MAX` or `LONG_MIN` and `ERANGE`, having read every digit, and
// `LONG_MAX` and `LONG_MIN` themselves are in range. Each subject is written from `limits.h`'s values,
// so the expectation holds whatever `long`'s width (C99 §7.20.1.4). A line is: the answer is the one
// wanted, the characters left unread, `errno` is `ERANGE`.
#include "test.h"
#include <limits.h>
#include <errno.h>
static void r(const char *format, unsigned long magnitude, long want) {
    char b[64], *end;
    long v;
    int n = sprintf(b, format, magnitude);
    errno = 0; v = strtol(b, &end, 0);
    printf("%d %d %d|", v == want, n - (int)(end - b), errno == ERANGE);
}
int main(void) {
    unsigned long max = LONG_MAX;
    r("%lu", max, LONG_MAX); r("%lu", max + 1, LONG_MAX); r("-%lu", max + 1, LONG_MIN); r("-%lu", max + 2, LONG_MIN);
    r("0x%lx", max, LONG_MAX); r("0x%lx", max + 1, LONG_MAX); r("-0x%lx", max + 1, LONG_MIN); r("-0x%lx", max + 2, LONG_MIN);
    r("%lu0", ULONG_MAX, LONG_MAX); r("-%lu0", ULONG_MAX, LONG_MIN); r("  -%lux", max + 1, LONG_MIN);
    r("9999999999999999999999999999999999999999%lu", 9, LONG_MAX); printf("\n");
    return 0;
}
