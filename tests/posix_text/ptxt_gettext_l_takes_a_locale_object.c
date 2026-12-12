// The six gettext functions of a locale object answer what the ones without the _l answer, for the
// object of "C", of "POSIX" and for a duplicate: no catalog is ever found, so the very msgid, or
// msgid_plural where n is not 1 (0, 2, 5, and 65537, which is 1 in 16 bits), errno unchanged; a
// domain that is current and bound to a directory has no catalog either; and with an object made the
// current locale by uselocale each answers the pointer its plain function answers
// (POSIX.1-2024 gettext_l, dgettext_l, dcgettext_l, ngettext_l, dngettext_l, dcngettext_l).
#include "test.h"
#include "text_prelude.h"
#include "posix_prelude.h"
#include <libintl.h>
#include <locale.h>
int main(void) {
    const char *a = "one", *b = "many";
    locale_t c = newlocale(LC_ALL_MASK, "C", (locale_t)0), p = newlocale(LC_MESSAGES_MASK, "POSIX", (locale_t)0);
    locale_t d = duplocale(c), old;
    errno = 0;
    pd(c != (locale_t)0); pd(p != (locale_t)0); pd(d != (locale_t)0); nl();
    pd(gettext_l(a, c) == a); pd(gettext_l(a, p) == a); pd(gettext_l(a, d) == a); nl();
    pd(dgettext_l("d", a, c) == a); pd(dgettext_l("d", a, d) == a); pd(dcgettext_l("d", a, LC_ALL, p) == a);
    pd(dcgettext_l("d", a, LC_MESSAGES, d) == a); nl();
    pd(ngettext_l(a, b, 1, c) == a); pd(ngettext_l(a, b, 0, p) == b); pd(ngettext_l(a, b, 2, d) == b);
    pd(ngettext_l(a, b, 0x10001ul, c) == b); nl();
    pd(dngettext_l("d", a, b, 1, d) == a); pd(dngettext_l("d", a, b, 5, c) == b); pd(dcngettext_l("d", a, b, 1, LC_ALL, p) == a);
    pd(dcngettext_l("d", a, b, 0, LC_ALL, d) == b); pd(dcngettext_l("d", a, b, 0x10001ul, LC_MESSAGES, c) == b); pd(errno); nl();
    textdomain("app"); bindtextdomain("app", "/opt/l");
    pd(gettext_l(a, c) == a); pd(dgettext_l("app", a, d) == a); pd(dngettext_l("app", a, b, 3, p) == b); ps(textdomain(0)); nl();
    old = uselocale(d); pd(old == LC_GLOBAL_LOCALE);
    pd(gettext_l(a, c) == gettext(a)); pd(dgettext_l("d", a, c) == dgettext("d", a));
    pd(dcgettext_l("d", a, LC_ALL, c) == dcgettext("d", a, LC_ALL)); pd(ngettext_l(a, b, 2, c) == ngettext(a, b, 2));
    pd(dngettext_l("d", a, b, 1, c) == dngettext("d", a, b, 1));
    pd(dcngettext_l("d", a, b, 7, LC_ALL, c) == dcngettext("d", a, b, 7, LC_ALL));
    pd(uselocale(old) == d); pd(errno); nl();
    return 0;
}
