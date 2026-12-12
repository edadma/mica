// libintl.h, first and alone, defines locale_t, and monetary.h and locale.h after it define the one
// type, libintl.h twice over. Each of the seven functions of a locale object has its page's type:
// strfmon_l's object comes before the format, the gettext functions' comes last
// (POSIX.1-2024 strfmon_l, gettext_l, dgettext_l, dcgettext_l, ngettext_l, dngettext_l, dcngettext_l).
#include <libintl.h>
static locale_t first;
#include <monetary.h>
#include <locale.h>
#include <libintl.h>
#include "test.h"
int main(void) {
    ssize_t (*f1)(char *restrict, size_t, locale_t, const char *restrict, ...) = strfmon_l;
    char *(*f2)(const char *, locale_t) = gettext_l;
    char *(*f3)(const char *, const char *, locale_t) = dgettext_l;
    char *(*f4)(const char *, const char *, int, locale_t) = dcgettext_l;
    char *(*f5)(const char *, const char *, unsigned long int, locale_t) = ngettext_l;
    char *(*f6)(const char *, const char *, const char *, unsigned long int, locale_t) = dngettext_l;
    char *(*f7)(const char *, const char *, const char *, unsigned long int, int, locale_t) = dcngettext_l;
    const char *a = "one", *b = "many";
    char buf[16];
    first = newlocale(LC_ALL_MASK, "C", (locale_t)0);
    pd(f1(buf, sizeof buf, first, "%n", 1.5)); ps(buf); putchar(' ');
    pd(f2(a, first) == a); pd(f3("d", a, first) == a); pd(f4("d", a, LC_MESSAGES, first) == a);
    pd(f5(a, b, 2, first) == b); pd(f6("d", a, b, 1, first) == a); pd(f7("d", a, b, 0, LC_MESSAGES, first) == b);
    putchar('.'); nl();
    return 0;
}
