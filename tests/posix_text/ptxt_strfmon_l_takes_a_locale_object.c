// `strfmon_l` formats as strfmon does for the locale object of "C", of "POSIX" and for a duplicate:
// monetary.h alone defines locale_t; each line is the answer and the string, or the answer and errno,
// E2BIG (7) where the result and its NUL exceed maxsize and EINVAL (22) for a conversion that is
// none; several values are read after the format; and with an object made the current locale by
// uselocale, and after the global one is back, it answers and writes what strfmon does
// (POSIX.1-2024 strfmon_l).
#include <monetary.h>
static locale_t early;
#include "test.h"
#include "text_prelude.h"
#include "posix_prelude.h"
#include <locale.h>
static char b[32], plain[32];
static void show(ssize_t n) { pd(n); if (n >= 0) { ps("["); ps(b); ps("]"); } else pd(errno); nl(); }
static void f(locale_t l, const char *format, double v) { errno = 0; show(strfmon_l(b, sizeof b, l, format, v)); }
static void same(locale_t l, const char *format, double v) {
    ssize_t n = strfmon_l(b, sizeof b, l, format, v);
    pd(n == strfmon(plain, sizeof plain, format, v) && !strcmp(b, plain));
}
int main(void) {
    locale_t c = newlocale(LC_ALL_MASK, "C", (locale_t)0), p = newlocale(LC_MONETARY_MASK, "POSIX", (locale_t)0);
    locale_t d, old;
    early = c;
    d = duplocale(early);
    pd(c != (locale_t)0); pd(p != (locale_t)0); pd(d != (locale_t)0); nl();
    f(c, "%n", 123.45);
    f(p, "%i", -123.45);
    f(d, "%(n", -5.25);
    f(c, "%=*#5n", 123.45);
    f(p, "%-10n", -1.5);
    f(d, "%.0n", 2.75);
    errno = 0; show(strfmon_l(b, sizeof b, c, "cost %n%% of %i!", 1.5, 20.0));
    errno = 0; show(strfmon_l(b, 6, d, "%n", 123.45));
    errno = 0; show(strfmon_l(b, 7, d, "%n", 123.45));
    errno = 0; show(strfmon_l(b, 0, c, "x"));
    errno = 0; show(strfmon_l(b, 1, p, ""));
    f(p, "%d", 1.0);
    f(d, "%", 1.0);
    old = uselocale(c); pd(old == LC_GLOBAL_LOCALE);
    same(c, "%n", 123.45); same(d, "%=0(#5.1n", -12.34); same(p, "%12#3.0i", -7.0);
    uselocale(old); same(c, "%+n", 5.25); nl();
    return 0;
}
