// `strtoul` negates a minus sign's value as an `unsigned long`, and past `ULONG_MAX` answers it and
// `ERANGE`; `ULONG_MAX` itself is in range. Each subject is written from `limits.h`'s `ULONG_MAX`, so
// the expectation holds whatever `long`'s width (C99 §7.20.1.4). `bump` is added to the subject's last
// digit: `ULONG_MAX` ends in 5, so 1 makes `ULONG_MAX + 1`. A line is: the answer is the one wanted,
// the characters left unread, `errno` is `ERANGE`.
#include "test.h"
#include <limits.h>
#include <errno.h>
static void r(const char *format, unsigned long magnitude, int bump, unsigned long want) {
    char b[64], *end;
    unsigned long v;
    int n = sprintf(b, format, magnitude);
    b[n - 1] += bump;
    errno = 0; v = strtoul(b, &end, 0);
    printf("%d %d %d|", v == want, n - (int)(end - b), errno == ERANGE);
}
int main(void) {
    r("-%lu", 1, 0, ULONG_MAX); r("-%lu", ULONG_MAX, 0, 1); r("%lu", ULONG_MAX, 0, ULONG_MAX); r("%lu", ULONG_MAX, 1, ULONG_MAX);
    r("-%lu", ULONG_MAX, 1, ULONG_MAX); r("0x%lx", ULONG_MAX, 0, ULONG_MAX); r("0x1%lx", ULONG_MAX, 0, ULONG_MAX);
    r("-%lu", 0, 0, 0); r("%lu0", ULONG_MAX, 0, ULONG_MAX); r("-%lu", ULONG_MAX / 2 + 1, 0, ULONG_MAX / 2 + 1); printf("\n");
    return 0;
}
