// `nl_langinfo` answers every item of langinfo.h for the POSIX locale (POSIX.1-2024 nl_langinfo, XBD
// 7.3): the codeset, UTF-8; the date and time formats; the names of the days and the months, their
// abbreviations, and the alternative month names, the same; the empty string for the era items, the
// alternative digits, the thousands separator and the currency symbol; the radix character and the
// yes and no expressions; and the empty string for a number that is no item. The 79 items are
// distinct numbers. `nl_langinfo_l` answers the same for a locale object. An abbreviation may be
// overwritten by the next call, a full name is not. The formats are what strftime's %c, %x, %X and %r
// stand for.
#include "test.h"
#include "posix_prelude.h"
#include <langinfo.h>
#include <locale.h>
#include <time.h>
static const nl_item all[] = {
    CODESET, D_T_FMT, D_FMT, T_FMT, T_FMT_AMPM, AM_STR, PM_STR,
    DAY_1, DAY_2, DAY_3, DAY_4, DAY_5, DAY_6, DAY_7,
    ABDAY_1, ABDAY_2, ABDAY_3, ABDAY_4, ABDAY_5, ABDAY_6, ABDAY_7,
    MON_1, MON_2, MON_3, MON_4, MON_5, MON_6, MON_7, MON_8, MON_9, MON_10, MON_11, MON_12,
    ABMON_1, ABMON_2, ABMON_3, ABMON_4, ABMON_5, ABMON_6, ABMON_7, ABMON_8, ABMON_9, ABMON_10, ABMON_11, ABMON_12,
    ALTMON_1, ALTMON_2, ALTMON_3, ALTMON_4, ALTMON_5, ALTMON_6, ALTMON_7, ALTMON_8, ALTMON_9, ALTMON_10, ALTMON_11,
    ALTMON_12,
    ABALTMON_1, ABALTMON_2, ABALTMON_3, ABALTMON_4, ABALTMON_5, ABALTMON_6, ABALTMON_7, ABALTMON_8, ABALTMON_9,
    ABALTMON_10, ABALTMON_11, ABALTMON_12,
    ERA, ERA_D_FMT, ERA_D_T_FMT, ERA_T_FMT, ALT_DIGITS, THOUSEP, CRNCYSTR,
    RADIXCHAR, YESEXPR, NOEXPR
};
static const unsigned char ends[] = { 7, 14, 21, 33, 45, 57, 69, 79 };
static void el(void) { putchar('.'); nl(); }
static void q(nl_item i) { ps(nl_langinfo(i)); putchar('|'); }
static void ql(nl_item i, locale_t l) { ps(nl_langinfo_l(i, l)); putchar('|'); }
static int same(const struct tm *tm, nl_item i, const char *conversion) {
    char a[40], b[40];
    size_t n = strftime(a, sizeof a, nl_langinfo(i), tm);
    return n != 0 && n == strftime(b, sizeof b, conversion, tm) && !strcmp(a, b);
}
int main(void) {
    unsigned n = sizeof all / sizeof all[0], i, j, e = 0, equal = 0;
    locale_t c = newlocale(LC_ALL_MASK, "POSIX", (locale_t)0);
    struct tm tm = { 6, 5, 14, 3, 1, 101, 6, 33, 0 };
    char *p, *r, buf[40];
    pu(n); el();
    for (i = 0; i < n; i++) {
        q(all[i]);
        if (i + 1 == ends[e]) { el(); e++; }
        for (j = i + 1; j < n; j++) if (all[i] == all[j]) equal++;
    }
    pu(equal); el();
    q(79); q(-1); q(1000); q(32767); q(-32767); el();
    ql(CODESET, c); ql(DAY_3, c); ql(ABDAY_3, c); ql(MON_9, c); ql(ABMON_5, c); ql(ALTMON_2, c); ql(ABALTMON_12, c);
    ql(T_FMT_AMPM, c); ql(YESEXPR, c); ql(ERA, c); ql(79, c); ql(-1, c); el();
    p = nl_langinfo(ABDAY_1); ps(p); putchar(' ');
    r = nl_langinfo(ABMON_2); pu(p == r); ps(p); putchar(' ');
    r = nl_langinfo_l(ABALTMON_3, c); pu(p == r); ps(p); putchar(' ');
    p = nl_langinfo(DAY_1); r = nl_langinfo(ABDAY_2); ps(p); putchar(' '); ps(r); putchar(' ');
    p = nl_langinfo(ALTMON_4); r = nl_langinfo(MON_4); pu(p == r); el();
    pu(same(&tm, D_T_FMT, "%c")); pu(same(&tm, D_FMT, "%x")); pu(same(&tm, T_FMT, "%X")); pu(same(&tm, T_FMT_AMPM, "%r"));
    strftime(buf, sizeof buf, nl_langinfo(D_T_FMT), &tm); ps(buf); el();
    return 0;
}
