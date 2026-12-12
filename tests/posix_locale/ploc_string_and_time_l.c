// string.h's, strings.h's and time.h's functions of a locale object (POSIX.1-2024 strcoll_l,
// strxfrm_l, strerror_l, strcasecmp_l, strncasecmp_l, strftime_l), for the POSIX locale's object:
// `strcoll_l` orders as strcmp, bytes unsigned; `strxfrm_l` answers the length and copies a string
// that fits, with a null array for a size of 0; `strerror_l` answers strerror's message, a known
// number's leaving errno alone; `strcasecmp_l` and `strncasecmp_l` ignore the case of the 26 letters
// alone, the second over at most n bytes; `strftime_l` writes what strftime writes, the names and
// formats the "C" locale's, and answers 0 for an array too small by one.
#include "test.h"
#include "posix_prelude.h"
#include <locale.h>
#include <strings.h>
#include <time.h>
static void el(void) { putchar('.'); nl(); }
int main(void) {
    static const int numbers[] = { 0, EPERM, ENOENT, EINVAL, ERANGE, EILSEQ, 9999, -1 };
    locale_t c = newlocale(LC_ALL_MASK, "C", (locale_t)0);
    struct tm tm = { 6, 5, 14, 3, 1, 101, 6, 33, 0 };
    char b[8], buf[64], plain[64];
    unsigned i;
    size_t n;
    sg(strcoll_l("abc", "abd", c)); sg(strcoll_l("b", "a", c)); sg(strcoll_l("", "", c)); sg(strcoll_l("a", "B", c));
    sg(strcoll_l("\xE9", "z", c)); sg(strcoll_l("ab", "abc", c)); el();
    memset(b, 'x', sizeof b);
    pu(strxfrm_l(b, "hello", 8, c)); ps(b); putchar(' '); pu(strxfrm_l(b, "toolongstring", 4, c));
    pu(strxfrm_l(NULL, "abc", 0, c)); pu(strxfrm_l(b, "", 8, c)); pu(b[0]); pu(strxfrm_l(b, "sevench", 8, c)); ps(b); el();
    for (i = 0; i < sizeof numbers / sizeof numbers[0]; i++) pu(!strcmp(strerror_l(numbers[i], c), strerror(numbers[i])));
    el();
    errno = 0; ps(strerror_l(ENOENT, c)); putchar(' '); pd(errno); ps(strerror_l(9999, c)); el();
    sg(strcasecmp_l("Hello", "hELLO", c)); sg(strcasecmp_l("abc", "ABD", c)); sg(strcasecmp_l("abd", "ABC", c));
    sg(strcasecmp_l("[", "A", c)); sg(strcasecmp_l("\xE9", "\xC9", c)); sg(strcasecmp_l("", "", c)); el();
    sg(strncasecmp_l("abcX", "ABCy", 3, c)); sg(strncasecmp_l("abcX", "ABCy", 4, c)); sg(strncasecmp_l("abc", "ABD", 0, c));
    sg(strncasecmp_l("ab", "AB", 5, c)); sg(strncasecmp_l("abz", "ABQ", 3, c)); el();
    n = strftime_l(buf, sizeof buf, "%A %B %d %Y %p %c", &tm, c); pu(n); ps(buf); el();
    pu(n == strftime(plain, sizeof plain, "%A %B %d %Y %p %c", &tm) && !strcmp(buf, plain));
    pu(strftime_l(buf, 4, "%a", &tm, c)); ps(buf); putchar(' '); pu(strftime_l(buf, 3, "%a", &tm, c));
    pu(strftime_l(buf, sizeof buf, "", &tm, c)); pu(strftime_l(buf, sizeof buf, "%x %X %r", &tm, c)); ps(buf); el();
    return 0;
}
