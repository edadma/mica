// `newlocale`, `duplocale`, `freelocale`, `uselocale` and `getlocalename_l` over the one locale, "C",
// which is the POSIX locale (POSIX.1-2024 newlocale and the rest): "C", "POSIX" and "" name it for any
// mask, with or without a base, and every answer is the same locale object; another name for a mask
// that chooses a category is ENOENT, and a mask with a bit that is no category's, or a null name,
// EINVAL. A copy is a locale object too, of the global locale as well; freeing one leaves the locale
// usable. The thread starts on the global locale, LC_GLOBAL_LOCALE; uselocale answers the one before,
// a null locale only asks, and what is no locale object is EINVAL and changes nothing. Each
// category's name is "C" in the object and in the global locale; a number that is no category has
// none. A category's mask is one bit and LC_ALL_MASK is all six.
#include "test.h"
#include "posix_prelude.h"
#include <locale.h>
static void pe(void) { pd(errno); errno = 0; }
static void el(void) { putchar('.'); nl(); }
int main(void) {
    locale_t c, d, e;
    int x = 0, i;
    errno = 0;
    c = newlocale(LC_ALL_MASK, "C", (locale_t)0);
    pu(c != (locale_t)0); pu(c != LC_GLOBAL_LOCALE); pe(); el();
    d = newlocale(LC_CTYPE_MASK, "POSIX", (locale_t)0); pu(d == c);
    d = newlocale(LC_TIME_MASK | LC_MESSAGES_MASK, "", c); pu(d == c);
    d = newlocale(0, "C", (locale_t)0); pu(d == c);
    d = newlocale(0, "xx_YY", (locale_t)0); pu(d == c); pe(); el();
    pu(newlocale(LC_ALL_MASK, "xx_YY", (locale_t)0) == (locale_t)0); pe();
    pu(newlocale(LC_NUMERIC_MASK, "c", c) == (locale_t)0); pe();
    pu(newlocale(LC_COLLATE_MASK, "POSIX.UTF-8", (locale_t)0) == (locale_t)0); pe();
    pu(newlocale(LC_MONETARY_MASK, "CC", (locale_t)0) == (locale_t)0); pe(); el();
    pu(newlocale(LC_ALL_MASK | 1, "C", (locale_t)0) == (locale_t)0); pe();
    pu(newlocale(128, "C", (locale_t)0) == (locale_t)0); pe();
    pu(newlocale(-1, "C", (locale_t)0) == (locale_t)0); pe();
    pu(newlocale(LC_ALL_MASK, NULL, (locale_t)0) == (locale_t)0); pe();
    pu(newlocale(128, "xx_YY", (locale_t)0) == (locale_t)0); pe(); el();

    e = duplocale(c); pu(e != (locale_t)0); pu(e != LC_GLOBAL_LOCALE);
    d = duplocale(LC_GLOBAL_LOCALE); pu(d != (locale_t)0); pu(d != LC_GLOBAL_LOCALE); pe();
    freelocale(e); freelocale(d); pt(getlocalename_l(LC_CTYPE, c));
    d = newlocale(LC_ALL_MASK, "POSIX", (locale_t)0); pu(d != (locale_t)0); pe(); el();

    pu(uselocale((locale_t)0) == LC_GLOBAL_LOCALE); pu(uselocale(c) == LC_GLOBAL_LOCALE); pu(uselocale((locale_t)0) == c);
    pu(uselocale(c) == c); pu(uselocale(LC_GLOBAL_LOCALE) == c); pu(uselocale((locale_t)0) == LC_GLOBAL_LOCALE); pe();
    pu(uselocale((locale_t)&x) == (locale_t)0); pe(); pu(uselocale((locale_t)0) == LC_GLOBAL_LOCALE);
    uselocale(c); pu(uselocale((locale_t)&x) == (locale_t)0); pe(); pu(uselocale((locale_t)0) == c); pe(); el();

    for (i = LC_ALL; i <= LC_MESSAGES; i++) { pt(getlocalename_l(i, c)); pt(getlocalename_l(i, LC_GLOBAL_LOCALE)); }
    pt(getlocalename_l(7, c)); pt(getlocalename_l(-1, LC_GLOBAL_LOCALE)); pe(); el();

    pd(LC_COLLATE_MASK); pd(LC_CTYPE_MASK); pd(LC_MONETARY_MASK); pd(LC_NUMERIC_MASK); pd(LC_TIME_MASK); pd(LC_MESSAGES_MASK);
    pd(LC_ALL_MASK);
    pu((LC_COLLATE_MASK | LC_CTYPE_MASK | LC_MESSAGES_MASK | LC_MONETARY_MASK | LC_NUMERIC_MASK | LC_TIME_MASK) == LC_ALL_MASK); el();
    return 0;
}
