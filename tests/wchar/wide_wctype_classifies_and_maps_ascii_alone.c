// In the "C" locale a wide character below 0x80 is in ctype.h's classes and every other — é, WEOF — in
// none: `wctype` names the twelve, 1 to 12, and `iswctype` reads them as the functions do; any other
// name is 0, the class of nothing. `towlower` and `towupper` map A-Z and a-z alone, `towctrans` as
// `wctrans` names them (C99 §7.25).
#include "test.h"
#include "wchar_prelude.h"
static const char *const names[12] = { "alnum", "alpha", "blank", "cntrl", "digit", "graph", "lower", "print", "punct", "space", "upper", "xdigit" };
static int (*const fs[12])(wint_t) = { iswalnum, iswalpha, iswblank, iswcntrl, iswdigit, iswgraph, iswlower, iswprint, iswpunct, iswspace, iswupper, iswxdigit };
static const wint_t cs[9] = { 'A', '1', ' ', '\n', '!', 'g', 0x7F, 0xE9, WEOF };
int main(void) {
    int i, j;
    for (i = 0; i < 12; i++) {
        wctype_t t = wctype(names[i]);
        pd(t);
        for (j = 0; j < 9; j++)
            putchar('0' + (iswctype(cs[j], t) != 0));
        putchar(' ');
        for (j = 0; j < 9; j++)
            putchar('0' + fs[i](cs[j]));
        nl();
    }
    pd(wctype("Alpha")); pd(wctype("")); pd(wctype("alphax")); pd(iswctype('a', 0)); pd(iswctype('a', 13)); nl();
    pu(towlower('A')); pu(towlower('a')); pu(towlower(0xC9)); pu(towlower('1')); pu(towupper('z')); pu(towupper(0xE9)); pu(towupper(WEOF));
    pu(towlower(WEOF)); pu(towupper('@')); pu(towupper('{')); nl();
    pd(wctrans("tolower")); pd(wctrans("toupper")); pd(wctrans("tolowe")); pd(wctrans("")); pu(towctrans('A', wctrans("tolower")));
    pu(towctrans('a', wctrans("toupper"))); pu(towctrans('A', 0)); pu(towctrans(0xC9, wctrans("tolower"))); pu(towctrans('z', 3)); nl();
    return 0;
}
