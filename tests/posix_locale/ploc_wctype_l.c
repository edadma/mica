// wctype.h's eighteen functions of a locale object (POSIX.1-2024 iswalnum_l and the rest): for a
// locale object, the POSIX locale's, each answers as its function without the locale does — over the
// characters to U+03FF, a line separator, a surrogate and WEOF none differs — and the classes have
// the POSIX locale's sizes, the wide characters from 0x80 up in none; each mapping changes 26.
// `wctype_l` and `wctrans_l` answer wctype's and wctrans's numbers, 0 for a name they do not know, and
// `iswctype_l` and `towctrans_l` take them, a class of 0 holding nothing and a mapping of 0 mapping as
// towctrans does.
#include "test.h"
#include "wchar_prelude.h"
#include <locale.h>
static int (*const with[12])(wint_t, locale_t) = { iswalnum_l, iswalpha_l, iswblank_l, iswcntrl_l, iswdigit_l, iswgraph_l,
    iswlower_l, iswprint_l, iswpunct_l, iswspace_l, iswupper_l, iswxdigit_l };
static int (*const base[12])(wint_t) = { iswalnum, iswalpha, iswblank, iswcntrl, iswdigit, iswgraph, iswlower, iswprint,
    iswpunct, iswspace, iswupper, iswxdigit };
static wint_t (*const map_with[2])(wint_t, locale_t) = { towlower_l, towupper_l };
static wint_t (*const map_base[2])(wint_t) = { towlower, towupper };
static const char *const names[12] = { "alnum", "alpha", "blank", "cntrl", "digit", "graph", "lower", "print", "punct",
    "space", "upper", "xdigit" };
static wint_t at(unsigned i) { return i < 0x400 ? i : i == 0x400 ? 0x2028 : i == 0x401 ? 0xD800 : WEOF; }
static void el(void) { putchar('.'); nl(); }
int main(void) {
    locale_t c = newlocale(LC_CTYPE_MASK, "C", (locale_t)0);
    unsigned f, i;
    for (f = 0; f < 12; f++) {
        unsigned differ = 0, count = 0;
        for (i = 0; i < 0x403; i++) {
            int a = with[f](at(i), c);
            if (!a != !base[f](at(i))) differ++;
            if (a) count++;
        }
        pu(differ); pu(count);
    }
    for (f = 0; f < 2; f++) {
        unsigned differ = 0, count = 0;
        for (i = 0; i < 0x403; i++) {
            wint_t a = map_with[f](at(i), c);
            if (a != map_base[f](at(i))) differ++;
            if (a != at(i)) count++;
        }
        pu(differ); pu(count);
    }
    el();
    for (f = 0; f < 12; f++) { wctype_t t = wctype_l(names[f], c); pu(t != 0 && t == wctype(names[f])); }
    pu(wctype_l("letter", c)); pu(wctype_l("", c)); pu(wctype_l("alphA", c)); el();
    for (f = 0; f < 12; f++) {
        unsigned differ = 0, count = 0;
        wctype_t t = wctype_l(names[f], c);
        for (i = 0; i < 0x403; i++) {
            int a = iswctype_l(at(i), t, c);
            if (!a != !iswctype(at(i), wctype(names[f]))) differ++;
            if (a) count++;
        }
        pu(differ); pu(count);
    }
    pu(iswctype_l(L'a', 0, c) != 0); el();
    pu(wctrans_l("tolower", c) != 0 && wctrans_l("tolower", c) == wctrans("tolower"));
    pu(wctrans_l("toupper", c) != 0 && wctrans_l("toupper", c) == wctrans("toupper"));
    pu(wctrans_l("tolower", c) != wctrans_l("toupper", c)); pu(wctrans_l("totitle", c)); pu(wctrans_l("", c));
    pu(towctrans_l(L'A', wctrans_l("tolower", c), c)); pu(towctrans_l(L'a', wctrans_l("toupper", c), c));
    pu(towctrans_l(L'a', wctrans_l("tolower", c), c)); pu(towctrans_l(0xC9, wctrans_l("tolower", c), c));
    pu(towctrans_l(L'a', 0, c) == towctrans(L'a', 0)); pu(towlower_l(0xC9, c)); pu(towupper_l(0xE9, c));
    pu(towlower_l(WEOF, c) == WEOF); pu(towupper_l(L'z', c)); pu(towlower_l(L'Z', c)); el();
    return 0;
}
